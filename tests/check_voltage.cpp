#include "ESS_Motion2350Pro.h"
#include "AdcInternal.h"
#include <cassert>
#include <cmath>
#include <cstdio>
#include <climits>

uint32_t clockMs=0;
int raw=0, bits=12, reference=3300, reads=0;
unsigned long millis() { return clockMs; }
int analogRead(int pin) { assert(pin==29); ++reads; return raw; }
int adcGetResolution() { return bits; }
int adcGetReferenceMv() { return reference; }
void sampleMv(int mv) {
  raw=static_cast<int>(mv*4095.0/(3300*6.1)+0.5);
}
void step(uint32_t ms) { clockMs+=ms; vinUpdate(); }
bool closeMv(int a,int b) { return std::abs(a-b)<=5; }

int main() {
  assert(vinGetScale()>6.09f&&vinGetScale()<6.11f);
  assert(vinGetOffsetMv()==0&&vinGetInterval()==100);
  assert(!batteryReadingValid()&&batteryPercent()==-1&&batteryState()==-1);
  assert(vinFilteredMv()==-1&&vinMinMv()==-1&&vinSampleCount()==0);
  raw=0; assert(vinReadRaw()==0&&vinReadMv()==-1&&vinReadVolts()<0);
  raw=4095; assert(vinReadMv()==-1);
  raw=-1; assert(vinReadRaw()==-1);
  sampleMv(7400);
  assert(closeMv(vinReadMv(),7400));
  assert(std::fabs(vinReadVolts()-7.4f)<0.01f);
  int before=reads; assert(closeMv(vinReadMeanMv(INT_MAX),7400)&&reads-before==64);
  assert(vinReadMeanMv(0)==-1);
  vinSetScale(NAN); vinSetOffsetMv(INT_MAX);
  assert(vinGetScale()>6.09f&&vinGetOffsetMv()==0);
  vinSetOffsetMv(100); assert(closeMv(vinReadMv(),7500));
  vinSetOffsetMv(0);
  vinSetScale(6); assert(vinGetScale()==6);
  vinSetScale(6.1f);
  vinSetFilter(0.5f); assert(vinGetFilter()==0.5f);
  vinSetFilter(0); assert(vinGetFilter()==0.5f);
  vinUpdate(); assert(batteryReadingValid()&&closeMv(vinFilteredMv(),7400));
  assert(vinSampleCount()==1&&closeMv(vinMinMv(),7400));
  sampleMv(7000); step(99); assert(vinSampleCount()==1);
  step(1); assert(vinSampleCount()==2&&closeMv(vinFilteredMv(),7200));
  assert(closeMv(vinMinMv(),7000)&&closeMv(vinMaxMv(),7400));
  vinResetStats(); assert(vinSampleCount()==0&&vinMaxMv()==-1);
  assert(batteryReadingValid());
  vinResetFilter(); assert(!batteryReadingValid());
  vinSetFilter(1); vinSetInterval(10); assert(vinGetInterval()==10);
  batterySetRangeMv(6000,8400);
  assert(batteryEmptyMv()==6000&&batteryFullMv()==8400);
  batterySetRangeMv(9000,6000); assert(batteryFullMv()==8400);
  batterySetLowMv(7000); batterySetCriticalMv(6500);
  batterySetCriticalMv(7500); assert(batteryCriticalMv()==6500&&batteryLowMv()==7000);
  batterySetHysteresisMv(100); assert(batteryHysteresisMv()==100);
  batterySetAlertDelay(50); assert(batteryAlertDelay()==50);
  sampleMv(7200); vinUpdate(); assert(batteryPercent()==50&&batteryState()==0);
  sampleMv(6800); step(10);
  assert(batteryIsLow()&&!batteryIsCritical()&&batteryState()==1&&!batteryAlertActive());
  step(40); assert(batteryLowDurationMs()==40&&!batteryAlertActive());
  step(10); assert(batteryAlertActive()&&batteryLowDurationMs()==50);
  batteryClearAlert(); assert(!batteryAlertActive());
  step(10); assert(batteryAlertActive());
  sampleMv(6400); step(10); assert(batteryIsCritical()&&batteryState()==2);
  sampleMv(6550); step(10); assert(batteryIsCritical());
  sampleMv(6700); step(10); assert(!batteryIsCritical()&&batteryIsLow());
  sampleMv(7050); step(10); assert(batteryIsLow());
  sampleMv(7200); step(10); assert(!batteryIsLow()&&batteryAlertActive());
  batteryClearAlert();
  sampleMv(8500); step(10); assert(batteryPercent()==100);
  sampleMv(5900); step(10); assert(batteryPercent()==0&&batteryIsCritical());
  raw=0; step(10); assert(!batteryReadingValid()&&batteryState()==-1);
  sampleMv(7400); step(10); assert(batteryReadingValid());
  clockMs+=1001; assert(!batteryReadingValid()&&vinFilteredMv()==-1);
  vinUpdate(); assert(batteryReadingValid());
  ++ess_detail::adcConfigEpoch(); bits=10; raw=377;
  assert(!batteryReadingValid()&&vinSampleCount()==0);
  vinUpdate(); assert(batteryReadingValid()&&vinSampleCount()==1);
  bits=12; ++ess_detail::adcConfigEpoch();
  clockMs=UINT32_MAX-5;
  sampleMv(6800); vinUpdate(); assert(batteryIsLow());
  step(10); assert(batteryReadingValid()&&batteryLowDurationMs()==10);
  step(40); assert(batteryAlertActive());
  batterySetLowMv(0); batterySetCriticalMv(0); vinUpdate();
  assert(batteryState()==-1&&!batteryIsLow());
  std::puts("Voltage and battery tests passed");
}
