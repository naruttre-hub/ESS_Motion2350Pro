#include "ESS_Motion2350Pro.h"
#include <hardware/gpio.h>
#include <cassert>
#include <cstdio>
#include <cstdint>

namespace {
uint32_t clockMs=0, latch=0, directions=0;
gpio_function_t mux[32]={};
int applied[4]={}, brakeWrites=0;
bool scheduledEmergency=false;
uint32_t emergencyAt=0;
uint32_t maskFor(int channel) { return uint32_t(3) << (8+channel*2); }
void assertBrake(MotorChannel m) {
  const auto mask=maskFor(m);
  assert((latch&mask)==mask && (directions&mask)==mask);
  assert(mux[8+2*m]==GPIO_FUNC_SIO && mux[9+2*m]==GPIO_FUNC_SIO);
  assert(applied[m]==0 && motorTarget(m)==0 && motorOutput(m)==0);
  assert(!motorIsRamping(m) && !motorIsRunning(m));
}
void assertDrive(MotorChannel m,int speed) {
  assert(mux[8+2*m]==GPIO_FUNC_PWM && mux[9+2*m]==GPIO_FUNC_PWM);
  assert(applied[m]==speed && motorOutput(m)==speed);
}
void assertAllBraked() {
  for(int i=0;i<4;++i) assertBrake(static_cast<MotorChannel>(i));
}
}
unsigned long millis(){return clockMs;}
void delay(unsigned long ms){clockMs+=static_cast<uint32_t>(ms);}
void pinMode(int,int){}
int digitalRead(int){return scheduledEmergency && clockMs>=emergencyAt?LOW:HIGH;}
void servoHoldAll(){}
void servoDetachAll(){}
void servoUpdate(){}
void vinUpdate(){}
bool batteryReadingValid(){return true;}
int batteryState(){return 0;}
bool batteryIsLow(){return false;}
bool batteryIsCritical(){return false;}

void writeMotor(int channel,int power){
  // Model Cytron PWM commands reclaiming both motor pins.
  const auto mask=maskFor(channel);
  assert((latch&mask)==0);
  applied[channel]=power;
  mux[8+2*channel]=mux[9+2*channel]=GPIO_FUNC_PWM;
}
void gpio_clr_mask(uint32_t mask){latch&=~mask;}
void gpio_set_dir_out_masked(uint32_t mask){directions|=mask;}
void gpio_set_function(unsigned int pin,gpio_function_t fn){
  assert(pin>=8 && pin<=15);
  if(fn==GPIO_FUNC_SIO) {
    assert((latch&(uint32_t(1)<<pin))==0);
    assert(applied[(pin-8)/2]==0);
  }
  mux[pin]=fn;
}
void gpio_set_mask(uint32_t mask){
  bool valid=false;
  for(int c=0;c<4;++c) if(mask==maskFor(c)) {
    assert(mux[8+2*c]==GPIO_FUNC_SIO && mux[9+2*c]==GPIO_FUNC_SIO);
    assert((directions&mask)==mask && applied[c]==0);
    valid=true;
  }
  assert(valid);
  latch|=mask;
  ++brakeWrites;
}

int main(){
  setDrive2WD(M1,M2);
  setMotor(M3,60);
  moveForward(100);
  assertDrive(M1,100); assertDrive(M2,100);
  brakeMotors();
  assertBrake(M1); assertBrake(M2); assertDrive(M3,60);
  const int first=brakeWrites;
  brakeMotors(); motorUpdate(); assert(brakeWrites==first);
  assertBrake(M1); assertBrake(M2);
  motorStop(M1); assertDrive(M1,0); assertBrake(M2);
  setMotor(M2,-90); assertDrive(M2,-90);

  motorSetRamp(M1,100);
  setMotor(M1,100); delay(20); motorUpdate();
  assertDrive(M1,20); assert(motorIsRamping(M1));
  motorBrake(M1); assertBrake(M1);
  delay(200); motorUpdate(); assertBrake(M1);
  setMotor(M1,-100); assert(motorIsRamping(M1)); delay(50); motorUpdate();
  assertDrive(M1,-50); delay(50); motorUpdate(); assertDrive(M1,-100);
  motorSetRamp(M1,0);

  motorBrakeAll(); assertAllBraked();
  motorStopAll();
  for(int i=0;i<4;++i) assertDrive(static_cast<MotorChannel>(i),0);
  safetySetMotorMode(1);
  motionEnable(false); assertAllBraked();
  setMotor(M1,100); motorStopAll(); motorResetAllConfig(); assertAllBraked();
  motorSetLimit(M2,50); motorSetRamp(M3,100); motorUpdate(); assertAllBraked();
  motionEnable(true); assert(motionEnabled());
  moveForward(80); assertDrive(M1,80); assertDrive(M2,50);
  motorResetAllConfig();

  emergencySetButton(21); emergencyEnable(true);
  scheduledEmergency=true; emergencyAt=clockMs+5;
  moveForward_time(80,100);
  assert(emergencyActive()&&!motionEnabled()); assertAllBraked();
  assert(!emergencyReset()); motionEnable(true); assert(!motionEnabled());
  scheduledEmergency=false;
  assert(emergencyReset()); motionEnable(true);
  emergencyEnable(false); assert(motionEnabled());
  moveBackward(50); assertDrive(M1,-50); assertDrive(M2,-50);

  motionSetTimeout(5);
  motorRun_time(M1,70,20);
  assert(motionTimedOut()&&!motionEnabled()); assertAllBraked();
  motionClearTimeout(); motionEnable(true); motionSetTimeout(0);

  setDrive4WD(M1,M2,M3,M4);
  moveForward(60); brakeMotors(); assertAllBraked();
  mecanumBegin(M1,M2,M3,M4);
  mecanumForward(70); mecanumBrake(); assertAllBraked();
  mecanumBackward(70);
  for(int i=0;i<4;++i) assertDrive(static_cast<MotorChannel>(i),-70);
  mecanumStop();
  for(int i=0;i<4;++i) assertDrive(static_cast<MotorChannel>(i),0);
  std::puts("Active brake board-path regression passed");
}
