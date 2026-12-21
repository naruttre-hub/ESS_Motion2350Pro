#include "ESS_Motion2350Pro.h"
#include <cmath>
#include "LineInternal.h"
#include "AdcInternal.h"

namespace {
constexpr int sampleLimit = 64;
int bits = 12;
int referenceMv = 3300;
int maxValue() { return (1 << bits) - 1; }
bool valid(int pin) { return pin == 26 || pin == 27; }
int clampInt(int v, int lo, int hi) { return v < lo ? lo : v > hi ? hi : v; }
float clampFloat(float v, float lo, float hi) { return v < lo ? lo : v > hi ? hi : v; }

struct ADCState {
  float alpha = 1.0f;
  float filtered = 0;
  bool filterReady = false;
  int threshold = 2048;
  int hysteresis = 0;
  bool above = false;
  bool comparisonReady = false;
  int low = 0;
  int high = 4095;
  int offset = 0;
  float gain = 1;
  bool collecting = false;
  bool sampled = false;
  int calMin = 0;
  int calMax = 0;
};
ADCState adc[2];
ADCState* channel(int pin) { return valid(pin) ? &adc[pin-26] : nullptr; }

int leftPin = 26, rightPin = 27;
int thresholds[2] = {-1,-1};
bool blackHigh = false;
int lineHysteresis = 0;
bool lineKnown[2] = {}, black[2] = {};
int whiteValues[2] = {}, blackValues[2] = {};
int appliedWhite[2] = {}, appliedBlack[2] = {};
bool whiteCaptured = false, blackCaptured = false, calibrated = false;

void resetComparison(ADCState& s) {
  s.comparisonReady = false;
}
void resetLineComparison() {
  lineKnown[0] = lineKnown[1] = false;
}
bool thresholdsReady() { return thresholds[0] >= 0 && thresholds[1] >= 0; }
void readPair(int* pair) {
  pair[0] = adcRead(leftPin);
  pair[1] = adcRead(rightPin);
}

int adjusted(int pin) {
  ADCState* s = channel(pin);
  if (!s) return 0;
  float v = (static_cast<float>(adcRead(pin)) + s->offset) * s->gain;
  return static_cast<int>(clampFloat(v, 0, maxValue()) + 0.5f);
}

bool compareAbove(int pin) {
  ADCState& s = *channel(pin);
  int v = adjusted(pin);
  if (!s.comparisonReady) {
    s.above = v >= s.threshold;
    s.comparisonReady = true;
  } else if (s.above) {
    if (v < s.threshold - s.hysteresis) s.above = false;
  } else if (v >= s.threshold + s.hysteresis) {
    s.above = true;
  }
  return s.above;
}

bool classify(int side, int value) {
  if (!thresholdsReady()) return false;
  const int t = thresholds[side];
  // Orient values so black is always on the high side.
  int oriented = blackHigh ? value : -value;
  int boundary = blackHigh ? t : -t;
  if (!lineKnown[side]) {
    black[side] = oriented >= boundary;
    lineKnown[side] = true;
  } else if (black[side]) {
    if (oriented < boundary - lineHysteresis) black[side] = false;
  } else if (oriented >= boundary + lineHysteresis) {
    black[side] = true;
  }
  return black[side];
}

float strength(int side, int value) {
  if (calibrated) {
    return clampFloat(static_cast<float>(value-appliedWhite[side]) /
                      (appliedBlack[side]-appliedWhite[side]), 0, 1);
  }
  float n = static_cast<float>(value)/maxValue();
  return blackHigh ? n : 1.0f-n;
}

void resetADC(ADCState& s) {
  s = ADCState{};
  s.threshold = (maxValue()+1)/2;
  s.high = maxValue();
}
}

int adcRead(int pin) {
  if (!valid(pin)) return 0;
  return clampInt(analogRead(pin), 0, maxValue());
}
int adcReadMean(int pin, int count) {
  if (!valid(pin) || count <= 0) return 0;
  count = clampInt(count,1,sampleLimit);
  long total = 0;
  for (int i=0;i<count;++i) total += adcRead(pin);
  return static_cast<int>(total/count);
}
int adcReadMin(int pin, int count) {
  if (!valid(pin) || count <= 0) return 0;
  count = clampInt(count,1,sampleLimit);
  int result=maxValue();
  for (int i=0;i<count;++i) { int v=adcRead(pin); if(v<result) result=v; }
  return result;
}
int adcReadMax(int pin, int count) {
  if (!valid(pin) || count <= 0) return 0;
  count = clampInt(count,1,sampleLimit);
  int result=0;
  for (int i=0;i<count;++i) { int v=adcRead(pin); if(v>result) result=v; }
  return result;
}
int adcReadMedian(int pin, int count) {
  if (!valid(pin) || count <= 0) return 0;
  count = clampInt(count,1,sampleLimit);
  int samples[sampleLimit];
  for(int i=0;i<count;++i) {
    int v=adcRead(pin), j=i;
    while(j>0 && samples[j-1]>v) { samples[j]=samples[j-1]; --j; }
    samples[j]=v;
  }
  return count%2 ? samples[count/2] : (samples[count/2-1]+samples[count/2])/2;
}
void adcSetResolution(int resolution) {
  if (resolution<8 || resolution>12) return;
  analogReadResolution(resolution);
  if(bits==resolution) return;
  bits=resolution;
  ++ess_detail::adcConfigEpoch();
  for(auto& s:adc) resetADC(s);
  lineResetCalibration();
  lineHysteresis=0;
}
int adcGetResolution() { return bits; }
void adcSetReferenceMv(int mv) {
  if(mv>0 && mv<=10000 && mv!=referenceMv) {
    referenceMv=mv;
    ++ess_detail::adcConfigEpoch();
  }
}
int adcGetReferenceMv() { return referenceMv; }
int adcReadMv(int pin) {
  if(!valid(pin)) return 0;
  return static_cast<int>((static_cast<int64_t>(adcRead(pin))*referenceMv+maxValue()/2)/maxValue());
}
void adcSetFilter(int pin,float alpha) {
  ADCState* s=channel(pin);
  if(s && std::isfinite(alpha) && alpha>=0 && alpha<=1) {
    s->alpha=alpha; s->filterReady=false;
  }
}
float adcGetFilter(int pin) { ADCState* s=channel(pin); return s?s->alpha:0; }
float adcFiltered(int pin) {
  ADCState* s=channel(pin); if(!s) return 0;
  float v=adjusted(pin);
  if(!s->filterReady) { s->filtered=v; s->filterReady=true; }
  else s->filtered += s->alpha*(v-s->filtered);
  return s->filtered;
}
void adcResetFilter(int pin) { ADCState* s=channel(pin); if(s) s->filterReady=false; }
void adcSetThreshold(int pin,int threshold) {
  ADCState* s=channel(pin);
  if(s) { s->threshold=clampInt(threshold,0,maxValue()); resetComparison(*s); }
}
int adcGetThreshold(int pin) { ADCState* s=channel(pin); return s?s->threshold:0; }
bool adcAbove(int pin) { return valid(pin) && compareAbove(pin); }
bool adcBelow(int pin) { return valid(pin) && !compareAbove(pin); }
void adcSetHysteresis(int pin,int width) {
  ADCState* s=channel(pin);
  if(s) { s->hysteresis=clampInt(width,0,maxValue()); resetComparison(*s); }
}
int adcGetHysteresis(int pin) { ADCState* s=channel(pin); return s?s->hysteresis:0; }
void adcSetRange(int pin,int low,int high) {
  ADCState* s=channel(pin);
  if(s && low>=0 && high<=maxValue() && low<high) { s->low=low; s->high=high; }
}
float adcNormalized(int pin) {
  ADCState* s=channel(pin);
  if(!s) return 0;
  return clampFloat(static_cast<float>(adjusted(pin)-s->low)/(s->high-s->low),0,1);
}
void adcSetOffset(int pin,int delta) {
  ADCState* s=channel(pin);
  if(s) { s->offset=clampInt(delta,-maxValue(),maxValue()); s->filterReady=false; resetComparison(*s); s->collecting=false; s->sampled=false; }
}
int adcGetOffset(int pin) { ADCState* s=channel(pin); return s?s->offset:0; }
void adcSetGain(int pin,float gain) {
  ADCState* s=channel(pin);
  if(s && std::isfinite(gain) && gain>0 && gain<=16) {
    s->gain=gain; s->filterReady=false; resetComparison(*s); s->collecting=false; s->sampled=false;
  }
}
float adcGetGain(int pin) { ADCState* s=channel(pin); return s?s->gain:0; }
void adcCalBegin(int pin) {
  ADCState* s=channel(pin);
  if(s) { s->collecting=true; s->sampled=false; s->calMin=s->calMax=0; }
}
void adcCalSample(int pin) {
  ADCState* s=channel(pin); if(!s || !s->collecting) return;
  int v=adjusted(pin);
  if(!s->sampled) { s->calMin=s->calMax=v; s->sampled=true; }
  else { if(v<s->calMin) s->calMin=v; if(v>s->calMax) s->calMax=v; }
}
int adcCalMin(int pin) { ADCState* s=channel(pin); return s&&s->sampled?s->calMin:0; }
int adcCalMax(int pin) { ADCState* s=channel(pin); return s&&s->sampled?s->calMax:0; }
bool adcCalEnd(int pin) {
  ADCState* s=channel(pin); if(!s || !s->collecting) return false;
  s->collecting=false;
  if(!s->sampled || s->calMin>=s->calMax) return false;
  adcSetRange(pin,s->calMin,s->calMax);
  return true;
}
void adcCalReset(int pin) {
  ADCState* s=channel(pin);
  if(s) { s->collecting=s->sampled=false; s->calMin=s->calMax=0; s->low=0; s->high=maxValue(); }
}

void lineSetPins(int left,int right) {
  if(!valid(left)||!valid(right)||left==right) return;
  if(left==leftPin && right==rightPin) return;
  leftPin=left; rightPin=right; lineResetCalibration();
}
int lineReadLeft() { return adcRead(leftPin); }
int lineReadRight() { return adcRead(rightPin); }
void lineSetThreshold(int left,int right) {
  if(left<0||right<0||left>maxValue()||right>maxValue()) {
    lineResetCalibration(); // v0.1.3 fail-closed: never retain stale thresholds.
    return;
  }
  thresholds[0]=left; thresholds[1]=right; calibrated=false;
  resetLineComparison();
}
int lineThresholdLeft() { return thresholds[0]; }
int lineThresholdRight() { return thresholds[1]; }
void lineSetBlackHigh(bool on) {
  if(blackHigh!=on) { blackHigh=on; calibrated=false; resetLineComparison(); }
}
bool lineBlackHigh() { return blackHigh; }
bool lineBlackLeft() { return thresholdsReady() && classify(0,lineReadLeft()); }
bool lineBlackRight() { return thresholdsReady() && classify(1,lineReadRight()); }
int lineMask() {
  if(!thresholdsReady()) return 0;
  int v[2]; readPair(v);
  bool l=classify(0,v[0]), r=classify(1,v[1]);
  return (l?1:0)|(r?2:0);
}
bool lineBlackAny() { return lineMask()!=0; }
bool lineBlackBoth() { return lineMask()==3; }
bool lineWhiteLeft() { return thresholdsReady() && !lineBlackLeft(); }
bool lineWhiteRight() { return thresholdsReady() && !lineBlackRight(); }
bool lineWhiteBoth() { return thresholdsReady() && lineMask()==0; }
float lineError() {
  if(!thresholdsReady()) return 0;
  int v[2]; readPair(v);
  return strength(1,v[1])-strength(0,v[0]);
}
void lineSetHysteresis(int width) { lineHysteresis=clampInt(width,0,maxValue()); resetLineComparison(); }
int lineGetHysteresis() { return lineHysteresis; }
void lineCaptureWhite() { readPair(whiteValues); whiteCaptured=true; }
void lineCaptureBlack() { readPair(blackValues); blackCaptured=true; }
bool lineApplyCalibration() {
  if(!whiteCaptured || !blackCaptured) return false;
  int l=blackValues[0]-whiteValues[0], r=blackValues[1]-whiteValues[1];
  // Require the same polarity and a nontrivial span on each sensor.
  const int minimumSpan=(maxValue()+1)/100;
  if(l==0||r==0||(l>0)!=(r>0)||
     (l<0?-l:l)<minimumSpan||(r<0?-r:r)<minimumSpan) return false;
  blackHigh=l>0;
  for(int j=0;j<2;++j) {
    thresholds[j]=(whiteValues[j]+blackValues[j])/2;
    appliedWhite[j]=whiteValues[j]; appliedBlack[j]=blackValues[j];
  }
  calibrated=true; resetLineComparison(); return true;
}
void lineResetCalibration() {
  whiteCaptured=blackCaptured=calibrated=false;
  thresholds[0]=thresholds[1]=-1;
  resetLineComparison();
}
bool lineHasCalibration() { return calibrated; }
void lineFollowStep(int speed,float gain) {
  if(!thresholdsReady() || speed<=0 || !std::isfinite(gain) || gain<0) { stopMotors(); return; }
  int v[2]; readPair(v);
  bool l=classify(0,v[0]), r=classify(1,v[1]);
  // Stop on missing line or intersection rather than guessing.
  if(l==r) { stopMotors(); return; }
  int base=clampInt(speed,0,255);
  float e=strength(1,v[1])-strength(0,v[0]);
  float correction=clampFloat(e*gain,-255,255);
  int left=static_cast<int>(clampFloat(base+correction,0,255)+0.5f);
  int right=static_cast<int>(clampFloat(base-correction,0,255)+0.5f);
  drive(left,right);
}
void lineFollowStop() { stopMotors(); }

bool ess_detail::lineSnapshot(int& mask,float& error) {
  mask=0; error=0;
  if(!thresholdsReady()) return false;
  int v[2]; readPair(v);
  bool l=classify(0,v[0]), r=classify(1,v[1]);
  mask=(l?1:0)|(r?2:0);
  error=strength(1,v[1])-strength(0,v[0]);
  return true;
}
