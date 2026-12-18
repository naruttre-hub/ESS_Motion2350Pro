#include "ESS_Motion2350Pro.h"
#include <cassert>
#include <climits>
#include <cstdio>
#include <vector>

namespace {
uint32_t clockMs = 0;
int applied[4] = {};
struct Event { int channel; int power; uint32_t at; };
std::vector<Event> events;

void expect(int a, int b, int c, int d) {
  assert(applied[0]==a && applied[1]==b && applied[2]==c && applied[3]==d);
}
void advance(uint32_t ms) {
  clockMs += ms;
  motorUpdate();
}
}
unsigned long millis() { return clockMs; }
void delay(unsigned long ms) { clockMs += static_cast<uint32_t>(ms); }
void writeMotor(int channel, int speed) {
  assert(channel >= 0 && channel < 4);
  applied[channel] = speed;
  events.push_back({channel, speed, clockMs});
}

int main() {
  motorResetAllConfig();
  assert(getDriveLimit()==255 && getDriveRamp()==0);
  setDriveTrim(-5,10);
  moveForward(100); expect(95,110,95,110);
  moveBackward(100); expect(-95,-110,-95,-110);
  moveBackward(70,80); expect(-70,-80,-70,-80);
  turnLeft(100); expect(-95,110,-95,110);
  turnRight(100); expect(95,-110,95,-110);
  pivotLeft(100); expect(0,110,0,110);
  pivotRight(100); expect(95,0,95,0);
  arcLeft(40,120); expect(40,120,40,120);
  arcRight(40,120); expect(120,40,120,40);
  moveBackward(INT_MIN,INT_MAX); expect(0,-255,0,-255);
  turnLeft(-1); expect(0,0,0,0);

  setDrive2WD(M2,M4);
  setMotor(M1,70); setMotor(M3,-80);
  drive(100,-100); expect(70,100,-80,-100);
  setDrive2WD(M2,M2); // Invalid: no change.
  setDrive4WD(M1,M2,M3,static_cast<MotorChannel>(255));
  turnRight(100); expect(70,95,-80,-110);
  brakeMotors(); expect(70,0,-80,0);
  setDriveLimit(90);
  motorSetLimit(M2,60);
  drive(255,255); expect(70,60,-80,90);
  assert(motorGetLimit(M2)==60 && motorGetLimit(M4)==255);
  setDriveLimit(50); expect(70,50,-80,50);
  assert(motorTarget(M2)==50 && motorTarget(M4)==50);
  setDriveLimit(200); expect(70,50,-80,50);
  setMotor(M4,255); expect(70,50,-80,200);
  setDriveLimit(0); expect(70,0,-80,0);
  drive(100,100); expect(70,0,-80,0);
  setDriveLimit(120);
  setDrive2WD(M1,M3); expect(0,0,0,0);
  setMotor(M4,200); expect(0,0,0,200); // Released group cap.
  setMotor(M2,200); expect(0,60,0,200); // Individual limit preserved.
  drive(200,200); expect(120,60,120,200);
  motorResetConfig(M1);
  setMotor(M1,200); expect(120,60,120,200); // Group cap survives reset.

  motorStopAll();
  setDrive2WD(M1,M2);
  motorResetAllConfig();
  setDriveLimit(255);
  setDriveTrim(0,0);
  motorSetRamp(M1,200);
  setDriveRamp(100);
  assert(getDriveRamp()==100 && motorGetRamp(M1)==200 && motorGetRamp(M2)==0);
  drive(100,100);
  advance(50); expect(25,50,0,0);
  advance(50); expect(50,100,0,0);
  advance(100); expect(100,100,0,0);
  stopMotors(); expect(0,0,0,0);
  setDriveRamp(200);
  drive(200,200);
  advance(50); expect(50,50,0,0);
  setDriveLimit(60);
  assert(motorTarget(M1)==60 && motorTarget(M2)==60);
  advance(200); expect(60,60,0,0);
  stopMotors();
  setDriveRamp(0);
  setDriveLimit(255);
  motorResetAllConfig();
  setDrive2WD(M1,M2);
  setMotor(M3,77);
  auto start=clockMs;
  events.clear();
  moveBackward_time(30,40,25);
  assert(clockMs-start==25);
  expect(0,0,77,0);
  bool left=false,right=false;
  for(const auto& e:events) {
    if(e.channel==0 && e.power==-30) left=true;
    if(e.channel==1 && e.power==-40) right=true;
  }
  assert(left && right);
  start=clockMs;
  drive_time(INT_MIN,INT_MAX,20);
  assert(clockMs-start==20);
  expect(0,0,77,0);
  drive(50,50);
  start=clockMs;
  drive_time(80,90,-1);
  assert(clockMs==start);
  expect(0,0,77,0);

  clockMs=UINT32_MAX-20;
  setDriveRamp(40);
  events.clear();
  start=clockMs;
  moveForward_time(100,60);
  assert(clockMs-start==60);
  expect(0,0,77,0);
  bool reached=false;
  for(const auto& e:events) if(e.channel==0 && e.power==100) reached=true;
  assert(reached);

  setDrive4WD(M4,M3,M2,M1);
  setDriveRamp(0);
  setDriveLimit(90);
  drive(50,100); expect(90,50,90,50);
  motorStopAll(); expect(0,0,0,0);
  std::puts("Drive system tests passed");
}
