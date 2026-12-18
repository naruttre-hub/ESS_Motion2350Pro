#include "ESS_Motion2350Pro.h"
#include "AdcInternal.h"
#include <cmath>

namespace {
constexpr int vinPin = 29;
constexpr int maxVinMv = 16000;
constexpr int maxSamples = 64;
float scale = 6.1f;
int offsetMv = 0;
float alpha = 0.25f;
uint32_t interval = 100;
uint32_t epoch = 0;
uint32_t lastSample = 0;
bool attempted = false, validSample = false;
float filtered = 0;
int minMv = 0, maxMv = 0;
uint32_t sampleCount = 0;
int emptyMv = 0, fullMv = 0;
int lowMv = 0, criticalMv = 0, hysteresis = 100;
uint32_t alertDelay = 500, lowSince = 0;
bool low = false, critical = false, alert = false;

uint32_t nowMs() { return static_cast<uint32_t>(millis()); }
int maxAdc() { return (1 << adcGetResolution()) - 1; }
bool fresh(uint32_t now) {
  const uint32_t ageLimit = interval*3 > 1000 ? interval*3 : 1000;
  return validSample && epoch == ess_detail::adcConfigEpoch() &&
         now-lastSample <= ageLimit;
}
void invalidateReading() {
  validSample = false;
  attempted = false;
  filtered = 0;
  low = critical = false;
  lowSince = 0;
}
void resetStats() { sampleCount=0; minMv=maxMv=0; }
void resetMeasurement() { invalidateReading(); resetStats(); }
void syncConfig() {
  if(epoch!=ess_detail::adcConfigEpoch()) {
    epoch=ess_detail::adcConfigEpoch();
    resetMeasurement();
  }
}
bool validThreshold(int mv) { return mv>=0 && mv<=maxVinMv; }
int readMv() {
  const int raw=vinReadRaw(), maximum=maxAdc();
  if(raw<=0 || raw>=maximum) return -1;
  const float v=static_cast<float>(raw)*adcGetReferenceMv()/maximum*scale+offsetMv;
  if(!std::isfinite(v)||v<1||v>maxVinMv) return -1;
  return static_cast<int>(v+0.5f);
}
void evaluate(int mv,uint32_t now) {
  const bool wasLow=low;
  if(criticalMv==0) critical=false;
  else if(critical) { if(mv>criticalMv+hysteresis) critical=false; }
  else if(mv<=criticalMv) critical=true;
  if(lowMv==0) low=false;
  else if(low) { if(mv>lowMv+hysteresis) low=false; }
  else if(mv<=lowMv) low=true;
  low=low||critical;
  if(low) {
    if(!wasLow) lowSince=now;
    if(now-lowSince>=alertDelay) alert=true;
  } else lowSince=0;
}
}

int vinReadRaw() {
  const int v=analogRead(vinPin);
  return v<0||v>maxAdc()?-1:v;
}
int vinReadMv() { return readMv(); }
float vinReadVolts() {
  const int mv=readMv();
  return mv<0?-1.0f:mv/1000.0f;
}
int vinReadMeanMv(int count) {
  if(count<=0) return -1;
  if(count>maxSamples) count=maxSamples;
  int32_t sum=0;
  for(int i=0;i<count;++i) {
    int v=readMv();
    if(v<0) return -1;
    sum+=v;
  }
  return (sum+count/2)/count;
}
void vinSetScale(float gain) {
  if(std::isfinite(gain)&&gain>=1&&gain<=20&&gain!=scale) {
    scale=gain; resetMeasurement();
  }
}
float vinGetScale() { return scale; }
void vinSetOffsetMv(int delta) {
  if(delta>=-5000&&delta<=5000&&delta!=offsetMv) {
    offsetMv=delta; resetMeasurement();
  }
}
int vinGetOffsetMv() { return offsetMv; }
void vinSetFilter(float weight) {
  if(std::isfinite(weight)&&weight>0&&weight<=1&&weight!=alpha) {
    alpha=weight; invalidateReading();
  }
}
float vinGetFilter() { return alpha; }
int vinFilteredMv() {
  return batteryReadingValid()?static_cast<int>(filtered+0.5f):-1;
}
void vinResetFilter() { invalidateReading(); }
void vinUpdate() {
  syncConfig();
  const uint32_t now=nowMs();
  if(attempted && now-lastSample<interval) return;
  const bool continued=fresh(now);
  int mv=readMv();
  lastSample=now; attempted=true;
  if(mv<0) {
    validSample=false; low=critical=false; lowSince=0;
    return;
  }
  if(!continued) { filtered=mv; low=critical=false; lowSince=0; }
  else filtered+=alpha*(mv-filtered);
  validSample=true;
  if(sampleCount==0) minMv=maxMv=mv;
  else { if(mv<minMv) minMv=mv; if(mv>maxMv) maxMv=mv; }
  if(sampleCount!=UINT32_MAX) ++sampleCount;
  evaluate(static_cast<int>(filtered+0.5f),now);
}
void vinSetInterval(uint32_t ms) {
  if(ms>=1&&ms<=60000) { interval=ms; invalidateReading(); }
}
uint32_t vinGetInterval() { return interval; }
int vinMinMv() { return epoch==ess_detail::adcConfigEpoch()&&sampleCount?minMv:-1; }
int vinMaxMv() { return epoch==ess_detail::adcConfigEpoch()&&sampleCount?maxMv:-1; }
void vinResetStats() { syncConfig(); resetStats(); }
uint32_t vinSampleCount() { return epoch==ess_detail::adcConfigEpoch()?sampleCount:0; }

void batterySetRangeMv(int lo,int hi) {
  if(lo>0&&lo<hi&&hi<=maxVinMv) { emptyMv=lo; fullMv=hi; }
}
int batteryEmptyMv() { return emptyMv; }
int batteryFullMv() { return fullMv; }
int batteryPercent() {
  int v=vinFilteredMv();
  if(v<0||emptyMv<=0||fullMv<=emptyMv) return -1;
  if(v<=emptyMv) return 0;
  if(v>=fullMv) return 100;
  return ((v-emptyMv)*100+(fullMv-emptyMv)/2)/(fullMv-emptyMv);
}
void batterySetLowMv(int mv) {
  if(validThreshold(mv)&&(mv==0||criticalMv<=mv)) {
    lowMv=mv; invalidateReading();
  }
}
int batteryLowMv() { return lowMv; }
void batterySetCriticalMv(int mv) {
  if(validThreshold(mv)&&(lowMv==0||mv<=lowMv)) {
    criticalMv=mv; invalidateReading();
  }
}
int batteryCriticalMv() { return criticalMv; }
void batterySetHysteresisMv(int mv) {
  if(mv>=0&&mv<=2000) { hysteresis=mv; invalidateReading(); }
}
int batteryHysteresisMv() { return hysteresis; }
bool batteryIsLow() { return batteryReadingValid()&&low; }
bool batteryIsCritical() { return batteryReadingValid()&&critical; }
int batteryState() {
  if(!batteryReadingValid()||(lowMv==0&&criticalMv==0)) return -1;
  return critical?2:low?1:0;
}
uint32_t batteryLowDurationMs() {
  return batteryIsLow()?lastSample-lowSince:0;
}
void batterySetAlertDelay(uint32_t ms) { alertDelay=ms; invalidateReading(); }
uint32_t batteryAlertDelay() { return alertDelay; }
bool batteryAlertActive() { return alert; }
void batteryClearAlert() { alert=false; }
bool batteryReadingValid() { return fresh(nowMs()); }
