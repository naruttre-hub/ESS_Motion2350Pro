#include "ESS_Motion2350Pro.h"
#include "SafetyInternal.h"
#include "PinUseInternal.h"

namespace {
constexpr int capacity = 32;
enum Fault { Emergency=1, CommandTimeout=2, Watchdog=3, BatteryLow=4, BatteryInvalid=5 };
struct LogEntry { int code; uint32_t time; };
LogEntry entries[capacity]={};
int head=0, count=0;
uint32_t dropped=0;
bool logging=true;
bool enabled=true, emergency=false, buttonEnabled=false, activeLow=true;
int buttonPin=21, servoMode=1, motorMode=0;
bool batteryStop=false, timedOut=false, wdActive=false, wdExpired=false;
uint32_t timeout=0, lastCommand=0, wdTimeout=0, wdFeed=0;
bool commandSeen=false;
unsigned faults=0;
bool polling=false;

uint32_t nowMs() { return static_cast<uint32_t>(millis()); }
unsigned flag(int code) { return 1u << static_cast<unsigned>(code-1); }
bool has(int code) { return (faults & flag(code))!=0; }
bool buttonPressed() {
  return buttonEnabled && digitalRead(buttonPin)==(activeLow?LOW:HIGH);
}
bool anyTarget() {
  for(int i=0;i<4;++i) {
    auto channel=static_cast<MotorChannel>(i);
    if(motorTarget(channel)!=0 || motorOutput(channel)!=0) return true;
  }
  return false;
}
void stopAll() {
  if(motorMode==1) motorBrakeAll(); else motorStopAll();
  if(servoMode==1) servoHoldAll();
  else if(servoMode==2) servoDetachAll();
}
void trip(int code) {
  if(!has(code)) {
    faults |= flag(code);
    errorLogPush(code);
  }
  enabled=false;
  stopAll();
}
void remove(int code) { faults &= ~flag(code); }
bool batteryHealthy() {
  return !batteryStop || (batteryReadingValid() && batteryState()==0);
}
}

void errorLogPush(int code) {
  if(!logging) return;
  if(count==capacity) {
    entries[head]={code,nowMs()};
    head=(head+1)%capacity;
    if(dropped!=UINT32_MAX) ++dropped;
  } else {
    entries[(head+count)%capacity]={code,nowMs()};
    ++count;
  }
}
int errorLogCount() { return count; }
int errorLogCapacity() { return capacity; }
void errorLogClear() { head=count=0; dropped=0; }
int errorLogCode(int index) { return index>=0&&index<count?entries[(head+index)%capacity].code:0; }
uint32_t errorLogTime(int index) { return index>=0&&index<count?entries[(head+index)%capacity].time:0; }
int errorLogLast() { return errorLogCode(count-1); }
uint32_t errorLogDropped() { return dropped; }
void errorLogEnable(bool on) { logging=on; }
bool errorLogEnabled() { return logging; }

void motionStop() { stopMotors(); }
void motionBrake() { brakeMotors(); }
bool motionEnabled() { return enabled && faults==0 && !emergency; }
void motionEnable(bool on) {
  if(!on) { enabled=false; stopAll(); return; }
  safetyPoll();
  if(faults==0 && !emergency && !buttonPressed() && batteryHealthy()) enabled=true;
}
void motionSetTimeout(uint32_t ms) { timeout=ms; }
uint32_t motionGetTimeout() { return timeout; }
bool motionTimedOut() { return timedOut; }
void motionClearTimeout() {
  timedOut=false;
  remove(CommandTimeout);
}
uint32_t motionLastCommandMs() { return commandSeen?lastCommand:0; }
uint32_t motionIdleMs() { return commandSeen?nowMs()-lastCommand:0; }
void motionUpdate() { motorUpdate(); servoUpdate(); }

void emergencySetButton(int pin) {
  // Onboard buttons only. Do not reassign an armed button.
  if(buttonEnabled || emergency || (pin!=20 && pin!=21)) return;
  buttonPin=pin;
}
void emergencyEnable(bool on) {
  if(!on) {
    if(buttonEnabled && !emergency && !buttonPressed()) {
      pinMode(buttonPin,INPUT_PULLUP);
      buttonEnabled=false;
      ess_detail::emergencyPin()=-1;
      ++ess_detail::buttonOwnershipEpoch();

    }
    return;
  }
  if(!buttonEnabled) {
    ess_detail::emergencyPin()=buttonPin;
    ++ess_detail::buttonOwnershipEpoch();
    pinMode(buttonPin,activeLow?INPUT_PULLUP:INPUT_PULLDOWN);
    buttonEnabled=true;
  }
  safetyPoll();
}
bool emergencyEnabled() { return buttonEnabled; }
void emergencyTrigger() { emergency=true; trip(Emergency); }
bool emergencyActive() { return emergency; }
bool emergencyReset() {
  if(buttonPressed()) return false;
  emergency=false; remove(Emergency);
  return true;
}
void emergencySetActiveLow(bool on) { if(!buttonEnabled&&!emergency) activeLow=on; }
bool emergencyGetActiveLow() { return activeLow; }
void safetySetServoMode(int mode) { if(mode>=0&&mode<=2) servoMode=mode; }
int safetyGetServoMode() { return servoMode; }
void safetySetMotorMode(int mode) { if(mode==0||mode==1) motorMode=mode; }
int safetyGetMotorMode() { return motorMode; }
void safetySetLowBatteryStop(bool on) {
  batteryStop=on;
  if(on) safetyPoll();
}
bool safetyLowBatteryStop() { return batteryStop; }
void safetyPoll() {
  if(polling) return;
  polling=true;
  const uint32_t now=nowMs();
  if(buttonPressed() && !emergency) emergencyTrigger();
  if(wdActive && !wdExpired && now-wdFeed>=wdTimeout) {
    wdExpired=true; trip(Watchdog);
  }
  if(timeout && commandSeen && !timedOut && anyTarget() && now-lastCommand>=timeout) {
    timedOut=true; trip(CommandTimeout);
  }
  if(batteryStop) {
    vinUpdate();
    if(!batteryReadingValid() || batteryState()<0) {
      if(!has(BatteryInvalid)) trip(BatteryInvalid);
    } else if(batteryIsLow() || batteryIsCritical()) {
      if(!has(BatteryLow)) trip(BatteryLow);
    }
  }
  polling=false;
}
bool safetyFaulted() { return faults!=0; }
int safetyFaultCode() {
  for(int code=Emergency;code<=BatteryInvalid;++code) if(has(code)) return code;
  return 0;
}
bool safetyClearFault() {
  safetyPoll();
  if(emergency || buttonPressed() || (wdActive&&wdExpired) || !batteryHealthy()) return false;
  faults=0; timedOut=false; wdExpired=false;
  // Explicit motionEnable(true) is still required after a trip.
  return true;
}

void watchdogStart(uint32_t ms) {
  if(ms==0 || ms>0x7FFFFFFFu || wdExpired) return;
  wdTimeout=ms; wdFeed=nowMs(); wdActive=true;
}
void watchdogFeed() {
  safetyPoll();
  if(wdActive&&!wdExpired) wdFeed=nowMs();
}
void watchdogStop() { wdActive=false; }
bool watchdogActive() { return wdActive; }
uint32_t watchdogTimeout() { return wdTimeout; }
bool watchdogExpired() { return wdExpired; }
int watchdogResetCause() { return 0; } // Software backend does not reset MCU.

bool ess_detail::safetyPermitMotor() { safetyPoll(); return motionEnabled(); }
void ess_detail::safetyNoteMotorCommand() { commandSeen=true; lastCommand=nowMs(); }
void ess_detail::safetyService() { safetyPoll(); }
bool ess_detail::safetyMonitoring() {
  return buttonEnabled || batteryStop || wdActive || timeout!=0 || !motionEnabled();
}
