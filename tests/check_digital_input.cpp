#include "ESS_Motion2350Pro.h"
#include "PinUseInternal.h"
#include <cassert>
#include <climits>
#include <cstdio>

namespace {
uint32_t clockMs=0;
int levels[8]={};
int modes[8]={};
bool servo[8]={};
int modeCalls=0, readCalls=0;
int scheduledPin=-1, scheduledLevel=LOW;
uint32_t scheduledAt=0;
void setLater(int pin,int level,uint32_t ms) {
  scheduledPin=pin; scheduledLevel=level; scheduledAt=clockMs+ms;
}
}
unsigned long millis() { return clockMs; }
void delay(unsigned long ms) {
  while (ms--) {
    ++clockMs;
    if (scheduledPin>=0 && clockMs==scheduledAt) {
      levels[scheduledPin]=scheduledLevel;
      scheduledPin=-1;
    }
  }
}
void pinMode(int pin,int mode) {
  assert(pin>=0 && pin<8); modes[pin]=mode; ++modeCalls;
}
int digitalRead(int pin) {
  assert(pin>=0 && pin<8); ++readCalls; return levels[pin];
}
bool servoAttached(int pin) { return pin>=0 && pin<8 && servo[pin]; }

int main() {
  assert(!inputConfigured(0) && !inputActive(0) && inputRead(0)==LOW);
  inputBegin(-1,true); inputBegin(8,true); inputBegin(20,true);
  inputDetach(0); inputUpdateAll();
  assert(modeCalls==0 && readCalls==0);
  servo[0]=true; inputBegin(0,true);
  assert(!inputConfigured(0) && !ess_detail::inputReserved(0));
  servo[0]=false;
  levels[0]=HIGH; inputBegin(0,true);
  assert(inputConfigured(0) && ess_detail::inputReserved(0));
  assert(modes[0]==INPUT_PULLUP && inputActiveLow(0) && !inputActive(0));
  assert(inputGetDebounce(0)==20 && !inputCounterEnabled(0));
  assert(!inputChanged(0) && !inputLatch(0));
  inputEnableCounter(0,true); inputCountEdge(0,FALLING);
  levels[0]=LOW; inputUpdate(0);
  assert(inputRead(0)==LOW && !inputActive(0));
  delay(10); levels[0]=HIGH; inputUpdate(0);
  delay(5); levels[0]=LOW; inputUpdate(0);
  delay(19); inputUpdate(0);
  assert(!inputFell(0) && inputCounter(0)==0);
  delay(1); inputUpdate(0);
  assert(inputFell(0) && inputChanged(0) && !inputRose(0));
  assert(inputActive(0) && inputLatch(0) && inputCounter(0)==1);
  assert(inputStableMs(0)==0);
  delay(10); assert(inputActiveMs(0)==10 && inputInactiveMs(0)==0);
  inputUpdate(0); assert(!inputChanged(0));
  inputLatchClear(0); assert(!inputLatch(0));
  inputUpdate(0); assert(inputLatch(0));
  levels[0]=HIGH; inputUpdate(0); delay(20); inputUpdate(0);
  assert(inputRose(0) && !inputActive(0) && inputCounter(0)==1);
  assert(inputLatch(0)); inputLatchClear(0); inputUpdate(0); assert(!inputLatch(0));
  delay(5); assert(inputInactiveMs(0)==5);
  inputSetActiveLow(0,false);
  assert(inputActive(0) && inputActiveMs(0)==0 && inputStableMs(0)==5);
  assert(inputLatch(0));
  inputSetDebounce(0,0);
  assert(inputGetDebounce(0)==0);
  inputCountEdge(0,CHANGE);
  levels[0]=LOW; inputUpdate(0);
  assert(inputFell(0) && !inputActive(0) && inputCounter(0)==2);
  levels[0]=HIGH; inputUpdate(0);
  assert(inputRose(0) && inputCounter(0)==3);
  inputCountEdge(0,999); levels[0]=LOW; inputUpdate(0);
  assert(inputCounter(0)==4);
  inputEnableCounter(0,false); levels[0]=HIGH; inputUpdate(0);
  assert(inputCounter(0)==4 && !inputCounterEnabled(0));
  inputCounterSet(0,INT_MAX); assert(inputCounter(0)==static_cast<uint32_t>(INT_MAX));
  inputCounterSet(0,-10); assert(inputCounter(0)==0);
  inputCounterSet(0,77); inputCounterReset(0); assert(inputCounter(0)==0);
  inputCountEdge(0,RISING); inputEnableCounter(0,true);
  levels[0]=LOW; inputUpdate(0); assert(inputCounter(0)==0);
  levels[0]=HIGH; inputUpdate(0); assert(inputCounter(0)==1);

  levels[1]=LOW; inputBegin(1,false);
  assert(!inputActiveLow(1) && !inputActive(1));
  inputSetDebounce(1,5);
  levels[1]=HIGH; inputUpdateAll();
  delay(5); inputUpdateAll();
  assert(inputRose(1) && inputActive(1) && !inputChanged(0));
  assert(inputWaitActive(1,0));
  auto start=clockMs;
  assert(!inputWaitInactive(1,4) && clockMs-start==4);
  setLater(1,LOW,3); start=clockMs;
  assert(inputWaitInactive(1,8) && clockMs-start==8);
  assert(inputFell(1));
  assert(!inputWaitChange(1,0));
  setLater(1,HIGH,2); start=clockMs;
  assert(inputWaitChange(1,7) && clockMs-start==7);
  setLater(1,LOW,2); start=clockMs; inputWaitInactive(1);
  assert(clockMs-start==7 && !inputActive(1));
  setLater(1,HIGH,1); start=clockMs; inputWaitActive(1);
  assert(clockMs-start==6 && inputActive(1));
  start=clockMs;
  assert(!inputWaitChange(1,3) && clockMs-start==3);
  assert(!inputWaitActive(7,100) && !inputWaitInactive(-1,100));
  inputWaitActive(8); inputWaitInactive(7);

  clockMs=UINT32_MAX-2;
  inputBegin(2,false); inputSetDebounce(2,5);
  levels[2]=HIGH; inputUpdate(2);
  delay(5); inputUpdate(2);
  assert(inputRose(2) && inputActive(2));
  delay(8); assert(inputStableMs(2)==8 && inputActiveMs(2)==8);
  inputDetach(0);
  assert(!inputConfigured(0) && !ess_detail::inputReserved(0));
  assert(modes[0]==INPUT && inputCounter(0)==0 && !inputLatch(0));
  inputBegin(0,false);
  assert(!inputActiveLow(0) && inputGetDebounce(0)==20 && !inputCounterEnabled(0));
  assert(inputCounter(0)==0 && !inputChanged(0));
  inputDetach(0); inputDetach(1); inputDetach(2);
  std::puts("Digital input API tests passed");
}
