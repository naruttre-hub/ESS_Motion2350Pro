#include "ESS_Motion2350Pro.h"
#include "SafetyInternal.h"
#include <cassert>
#include <cstdio>
uint32_t clockMs=0;
int target[4]={}, output[4]={}, button=HIGH, holds=0, detaches=0;
int battery=0; bool valid=true;
unsigned long millis(){return clockMs;}
void pinMode(int pin,int mode){assert(pin==20||pin==21);assert(mode==INPUT_PULLUP||mode==INPUT_PULLDOWN);}
int digitalRead(int){return button;}
int motorTarget(MotorChannel m){return target[m];}
int motorOutput(MotorChannel m){return output[m];}
void motorStopAll(){for(int i=0;i<4;++i)target[i]=output[i]=0;}
void motorBrakeAll(){motorStopAll();}
void stopMotors(){motorStopAll();}
void brakeMotors(){stopMotors();}
void servoHoldAll(){++holds;}
void servoDetachAll(){++detaches;}
void motorUpdate(){ess_detail::safetyService();}
void servoUpdate(){}
void vinUpdate(){}
bool batteryReadingValid(){return valid;}
int batteryState(){return battery;}
bool batteryIsLow(){return battery==1||battery==2;}
bool batteryIsCritical(){return battery==2;}
void command(){if(ess_detail::safetyPermitMotor()){ess_detail::safetyNoteMotorCommand();target[0]=output[0]=100;}}
void step(uint32_t ms){clockMs+=ms;motionUpdate();}
int main(){
  assert(motionEnabled()&&!safetyFaulted()&&errorLogCapacity()==32);
  motionSetTimeout(100);command();step(99);assert(output[0]==100);
  step(1);assert(output[0]==0&&motionTimedOut()&&!motionEnabled()&&safetyFaultCode()==2);
  command();assert(output[0]==0);
  motionClearTimeout();assert(!motionTimedOut()&&!motionEnabled());
  motionEnable(true);command();assert(output[0]==100);
  motionSetTimeout(0);emergencySetButton(21);emergencyEnable(true);
  button=LOW;step(1);assert(emergencyActive()&&output[0]==0&&!emergencyReset());
  emergencyEnable(false);assert(emergencyEnabled());
  button=HIGH;assert(emergencyReset());assert(!motionEnabled());
  motionEnable(true);command();assert(output[0]==100);
  watchdogStart(50);step(49);watchdogFeed();step(49);assert(!watchdogExpired());
  step(1);assert(watchdogExpired()&&!motionEnabled()&&output[0]==0);
  watchdogFeed();assert(watchdogExpired()&&!safetyClearFault());
  watchdogStop();assert(safetyClearFault()&&!motionEnabled());
  motionEnable(true);command();
  safetySetLowBatteryStop(true);battery=1;step(1);
  assert(safetyFaultCode()==4&&output[0]==0&&!safetyClearFault());
  battery=0;assert(safetyClearFault());motionEnable(true);command();
  valid=false;step(1);assert(safetyFaultCode()==5&&!motionEnabled());
  valid=true;assert(safetyClearFault());motionEnable(true);
  safetySetLowBatteryStop(false);safetySetServoMode(2);motionEnable(false);
  assert(detaches>0&&!motionEnabled());
  motionEnable(true);command();assert(output[0]==100);
  motionStop();assert(output[0]==0);motionBrake();
  errorLogClear();for(int i=1;i<=40;++i){++clockMs;errorLogPush(i);}
  assert(errorLogCount()==32&&errorLogDropped()==8&&errorLogCode(0)==9&&errorLogLast()==40);
  assert(errorLogTime(31)==clockMs);errorLogEnable(false);errorLogPush(99);
  assert(errorLogLast()==40&&!errorLogEnabled());
  errorLogEnable(true);clockMs=UINT32_MAX-10;watchdogStart(20);step(20);
  assert(watchdogExpired()&&watchdogResetCause()==0);
  std::puts("Safety API tests passed");
}
