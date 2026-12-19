#include "ESS_Motion2350Pro.h"
#include <cassert>
#include <cmath>
#include <climits>
#include <cstdio>
#include <vector>

int resolution=12, raw[2]={0,0}, leftPower=0,rightPower=0, reads=0;
std::vector<int> samples;
size_t cursor=0;
int analogRead(int pin) {
  assert(pin==26||pin==27); ++reads;
  if(cursor<samples.size()) return samples[cursor++];
  return raw[pin-26];
}
void analogReadResolution(int b) { resolution=b; }
void drive(int l,int r) { leftPower=l; rightPower=r; }
void stopMotors() { drive(0,0); }
void sequence(std::initializer_list<int> list) { samples=list; cursor=0; }
bool near(float a,float b) { return std::fabs(a-b)<0.001f; }

int main() {
  assert(adcGetResolution()==12 && adcGetReferenceMv()==3300);
  assert(adcRead(29)==0 && reads==0);
  raw[0]=4095; assert(adcRead(26)==4095 && adcReadMv(26)==3300);
  adcSetReferenceMv(3000); assert(adcReadMv(26)==3000);
  adcSetReferenceMv(-1); assert(adcGetReferenceMv()==3000);
  sequence({10,30,20,40}); assert(adcReadMean(26,4)==25);
  sequence({10,30,20,40}); assert(adcReadMin(26,4)==10);
  sequence({10,30,20,40}); assert(adcReadMax(26,4)==40);
  sequence({40,10,30,20}); assert(adcReadMedian(26,4)==25);
  sequence({40,10,30}); assert(adcReadMedian(26,3)==30);
  int before=reads; assert(adcReadMean(26,0)==0 && reads==before);
  adcReadMean(26,INT_MAX); assert(reads-before==64);
  raw[0]=100; adcSetOffset(26,10); adcSetGain(26,2);
  assert(adcGetOffset(26)==10 && near(adcGetGain(26),2));
  adcSetFilter(26,0.5f); assert(near(adcGetFilter(26),0.5f));
  assert(near(adcFiltered(26),220));
  raw[0]=200; assert(near(adcFiltered(26),320));
  adcResetFilter(26); assert(near(adcFiltered(26),420));
  adcSetGain(26,NAN); adcSetFilter(26,-1);
  assert(near(adcGetGain(26),2) && near(adcGetFilter(26),0.5f));
  adcSetOffset(26,0); adcSetGain(26,1);
  adcSetThreshold(26,100); adcSetHysteresis(26,10);
  assert(adcGetThreshold(26)==100 && adcGetHysteresis(26)==10);
  raw[0]=95; assert(adcBelow(26));
  raw[0]=109; assert(!adcAbove(26));
  raw[0]=110; assert(adcAbove(26));
  raw[0]=90; assert(adcAbove(26));
  raw[0]=89; assert(adcBelow(26));
  adcSetRange(26,100,300);
  raw[0]=200; assert(near(adcNormalized(26),0.5f));
  adcSetRange(26,300,100); assert(near(adcNormalized(26),0.5f));
  adcCalBegin(26); raw[0]=100; adcCalSample(26);
  assert(!adcCalEnd(26));
  adcCalBegin(26); raw[0]=300; adcCalSample(26); raw[0]=100; adcCalSample(26);
  assert(adcCalMin(26)==100 && adcCalMax(26)==300 && adcCalEnd(26));
  raw[0]=250; assert(near(adcNormalized(26),0.75f));
  adcCalReset(26); assert(adcCalMin(26)==0 && adcCalMax(26)==0);
  assert(near(adcNormalized(26),250.0f/4095));
  adcSetResolution(10); assert(resolution==10 && adcGetResolution()==10);
  assert(adcGetThreshold(26)==512 && adcGetHysteresis(26)==0);
  adcSetResolution(16); assert(adcGetResolution()==10);
  adcSetResolution(12);

  assert(!lineHasCalibration() && lineThresholdLeft()==-1 && lineThresholdRight()==-1);
  assert(!lineBlackAny() && !lineWhiteBoth());
  drive(100,100); lineFollowStep(100,100); assert(leftPower==0 && rightPower==0);
  lineSetPins(26,29); raw[0]=2500; raw[1]=3500;
  assert(lineReadLeft()==2500 && lineReadRight()==3500);
  lineCaptureWhite(); assert(!lineApplyCalibration());
  raw[0]=1650; raw[1]=2650; lineCaptureBlack();
  assert(lineApplyCalibration() && lineHasCalibration() && !lineBlackHigh());
  assert(lineThresholdLeft()==2075 && lineThresholdRight()==3075);
  assert(lineMask()==3 && lineBlackBoth());
  raw[0]=2500; raw[1]=3500;
  assert(lineWhiteLeft() && lineWhiteRight() && lineWhiteBoth());
  raw[0]=1650; assert(lineBlackLeft() && !lineBlackRight() && lineBlackAny());
  assert(lineMask()==1 && near(lineError(),-1));
  lineFollowStep(100,50); assert(leftPower==50 && rightPower==150);
  raw[0]=2500; raw[1]=2650; assert(lineMask()==2 && near(lineError(),1));
  lineFollowStep(100,50); assert(leftPower==150 && rightPower==50);
  raw[0]=1650; lineFollowStep(100,50); assert(leftPower==0&&rightPower==0);
  raw[0]=2500; raw[1]=3500; lineFollowStep(100,50); assert(leftPower==0&&rightPower==0);
  lineSetHysteresis(20); assert(lineGetHysteresis()==20);
  raw[0]=2076; assert(!lineBlackLeft());
  raw[0]=2056; assert(!lineBlackLeft());
  raw[0]=2055; assert(lineBlackLeft());
  raw[0]=2095; assert(lineBlackLeft());
  raw[0]=2096; assert(!lineBlackLeft());
  // Failed capture does not destroy the last applied calibration.
  raw[0]=2499; raw[1]=3501; lineCaptureBlack();
  assert(!lineApplyCalibration() && lineHasCalibration() && lineThresholdLeft()==2075);
  lineResetCalibration(); assert(!lineHasCalibration() && !lineWhiteBoth());
  raw[0]=100; raw[1]=200; lineCaptureWhite();
  raw[0]=900; raw[1]=800; lineCaptureBlack();
  assert(lineApplyCalibration() && lineBlackHigh());
  assert(lineThresholdLeft()==500 && lineThresholdRight()==500);
  lineSetBlackHigh(false); assert(!lineHasCalibration());
  lineSetThreshold(1000,2000); assert(!lineHasCalibration());
  lineSetHysteresis(0); raw[0]=1000; raw[1]=2001;
  assert(lineMask()==1);
  lineSetThreshold(-1,0); assert(lineThresholdLeft()==-1 && lineThresholdRight()==-1 && !lineBlackAny());
  lineSetPins(27,26); assert(lineThresholdLeft()==-1 && lineReadLeft()==2001);
  adcSetResolution(8); assert(lineGetHysteresis()==0 && lineThresholdRight()==-1);
  drive(100,100); lineFollowStop(); assert(leftPower==0&&rightPower==0);
  std::puts("Analog and line sensor tests passed");
}
