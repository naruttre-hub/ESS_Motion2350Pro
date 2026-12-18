#include "ESS_Motion2350Pro.h"
#include <cassert>
#include <climits>
#include <cstdio>
#include <vector>

namespace {
uint32_t clockMs=0;
int applied[4]={};
struct Event { int channel; int power; uint32_t at; };
std::vector<Event> events;
}
unsigned long millis() { return clockMs; }
void delay(unsigned long ms) { clockMs+=static_cast<uint32_t>(ms); }
void writeMotor(int channel,int speed) {
  assert(channel>=0 && channel<4);
  applied[channel]=speed;
  events.push_back({channel,speed,clockMs});
}

int main() {
  motorResetAllConfig();
  assert(motorGetLimit(M1)==255 && motorGetRamp(M1)==0 && !motorGetReverse(M1));
  setMotor(M1,INT_MAX);
  assert(motorOutput(M1)==255 && applied[0]==255);
  setMotor(M1,INT_MIN);
  assert(applied[0]==-255 && events[events.size()-2].power==0);
  setMotors(1,2,3,4);
  assert(applied[0]==1 && applied[1]==2 && applied[2]==3 && applied[3]==4);
  motorSetReverse(M1,true);
  assert(!motorIsRunning(M1) && motorGetReverse(M1));
  motorForward(M1,80);
  assert(motorTarget(M1)==-80 && motorOutput(M1)==-80);
  motorBackward(M1,100);
  assert(motorOutput(M1)==100);
  motorSetLimit(M1,40);
  assert(motorTarget(M1)==40 && applied[0]==40);
  motorSetLimit(M1,200);
  assert(motorOutput(M1)==40);
  motorForward(M1,-1);
  assert(motorOutput(M1)==0);
  motorSetLimit(M1,-10);
  motorBackward(M1,100);
  assert(motorOutput(M1)==0);
  motorResetConfig(M1);
  assert(!motorGetReverse(M1) && motorGetLimit(M1)==255);
  motorSetRamp(M1,100);
  setMotor(M1,100);
  assert(motorIsRamping(M1) && !motorIsRunning(M1));
  delay(25); motorUpdate();
  assert(motorOutput(M1)==25);
  setMotor(M1,100);
  delay(25); motorUpdate();
  assert(motorOutput(M1)==50);
  setMotor(M1,200);
  delay(50); motorUpdate();
  assert(motorOutput(M1)==125);
  motorSetLimit(M1,80);
  assert(motorOutput(M1)==80 && motorTarget(M1)==80);
  motorStop(M1);
  assert(!motorIsRunning(M1) && !motorIsRamping(M1));
  delay(200); motorUpdate();
  assert(applied[0]==0);

  motorResetAllConfig();
  motorSetRamp(M1,100);
  clockMs=UINT32_MAX-49;
  setMotor(M1,-100);
  delay(50); motorUpdate();
  assert(motorOutput(M1)==-50);
  delay(50); motorUpdate();
  assert(motorOutput(M1)==-100 && !motorIsRamping(M1));
  setMotor(M1,100);
  delay(50); motorUpdate();
  assert(motorOutput(M1)==0 && motorIsRamping(M1));
  delay(50); motorUpdate();
  assert(motorOutput(M1)==100);
  motorBrake(M1);
  assert(motorOutput(M1)==0);
  setMotor(M1,100);
  motorSetRamp(M1,0);
  assert(motorOutput(M1)==100);
  motorBrakeAll();
  for (int i=0;i<4;++i) assert(applied[i]==0);

  // Drive compatibility: explicit pair ignores trim; only drive wheels stop.
  motorResetAllConfig();
  setDrive2WD(M1,M2);
  setDriveTrim(-5,0);
  setMotor(M3,90);
  moveForward(130);
  assert(applied[0]==125 && applied[1]==130 && applied[2]==90);
  moveForward(120,130);
  assert(applied[0]==120 && applied[1]==130);
  stopMotors();
  assert(applied[0]==0 && applied[1]==0 && applied[2]==90);
  setDriveTrim(20,20);
  moveForward(0);
  assert(applied[0]==0 && applied[1]==0);
  setDrive2WD(M1,M1); // Invalid map leaves the old pair unchanged.
  drive(30,40);
  assert(applied[0]==30 && applied[1]==40 && applied[2]==90);
  stopMotors();
  motorSetRamp(M1,100);
  motorSetRamp(M2,100);
  setDriveTrim(0,0);
  auto start=clockMs;
  events.clear();
  moveForward_time(100,200);
  assert(clockMs-start==200 && applied[0]==0 && applied[1]==0 && applied[2]==90);
  bool reached=false;
  for(const auto& e:events) if(e.channel==0 && e.power==100) reached=true;
  assert(reached);
  start=clockMs;
  motorRun_time(M3,60,25);
  assert(clockMs-start==25 && applied[2]==0);
  motorRun_time(M1,100,0);
  assert(!motorIsRamping(M1));
  auto invalid=static_cast<MotorChannel>(255);
  auto before=events.size();
  setMotor(invalid,80); motorSetReverse(invalid,true);
  motorSetLimit(invalid,50); motorSetRamp(invalid,100);
  motorStop(invalid); motorResetConfig(invalid); motorRun_time(invalid,100,100);
  assert(events.size()==before && motorOutput(invalid)==0 && !motorIsRunning(invalid));
  motorStopAll();
  std::puts("Motor and drive tests passed");
}
