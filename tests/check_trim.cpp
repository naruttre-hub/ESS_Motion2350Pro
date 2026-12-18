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
void expect(int a,int b,int c,int d) {
  assert(applied[0]==a && applied[1]==b && applied[2]==c && applied[3]==d);
}
}
unsigned long millis() { return clockMs; }
void delay(unsigned long ms) { clockMs += static_cast<uint32_t>(ms); }
void writeMotor(int channel,int speed) {
  assert(channel>=0 && channel<4 && speed>=-255 && speed<=255);
  applied[channel]=speed;
  events.push_back({channel,speed,clockMs});
}

int main() {
  motorResetAllConfig();
  setDrive2WD(M1,M2);
  assert(trimEnabled() && !trimMotorEnabled());
  assert(getLeftTrim()==0 && getRightTrim()==0);
  assert(!trimCalibrationActive() && trimCalibrationMotor()==-1);
  auto before=events.size();
  setDriveTrim(-5,10);
  assert(getLeftTrim()==-5 && getRightTrim()==10);
  assert(trimPreviewLeft(150)==145 && trimPreviewRight(150)==160);
  assert(trimPreviewRight(0)==0 && trimPreviewLeft(INT_MIN)==0);
  assert(trimPreviewRight(INT_MAX)==255);
  assert(events.size()==before);
  moveForward(150); expect(145,160,0,0);
  moveForward(150,150); expect(150,150,0,0);
  moveBackward(100); expect(-95,-110,0,0);
  trimEnable(false);
  moveForward(100); expect(100,100,0,0);
  assert(getLeftTrim()==-5 && !trimEnabled());
  trimEnable(true);
  setLeftTrim(INT_MIN); setRightTrim(INT_MAX);
  assert(getLeftTrim()==-255 && getRightTrim()==255);
  trimAdjustLeft(INT_MAX); trimAdjustRight(INT_MIN);
  assert(getLeftTrim()==255 && getRightTrim()==-255);
  resetDriveTrim();
  assert(getLeftTrim()==0 && getRightTrim()==0);
  stopMotors();

  trimMotorSet(M1,10);
  trimForwardSet(M1,5); trimBackwardSet(M1,-20);
  trimDeadbandSet(M1,15);
  assert(trimMotorGet(M1)==10 && trimForwardGet(M1)==5 && trimBackwardGet(M1)==-20);
  assert(trimDeadbandGet(M1)==15);
  assert(trimMotorPreview(M1,100)==100);
  trimMotorEnable(true);
  assert(trimMotorEnabled());
  assert(trimMotorPreview(M1,0)==0 && trimMotorPreview(M1,-15)==0);
  assert(trimMotorPreview(M1,16)==31 && trimMotorPreview(M1,-100)==-90);
  assert(trimMotorPreview(M1,INT_MAX)==255);
  assert(trimMotorPreview(M1,INT_MIN)==-245);
  setDriveTrim(-5,0);
  moveForward(100); expect(110,100,0,0);
  moveForward(100,100); expect(115,100,0,0);
  drive(-100,100); expect(-90,100,0,0);
  motorSetReverse(M1,true); motorSetLimit(M1,80);
  setMotor(M1,100); expect(-80,100,0,0);
  setMotor(M1,0); expect(0,100,0,0);
  motorResetConfig(M1);
  assert(trimMotorGet(M1)==10);
  setMotor(M1,100); expect(115,100,0,0);
  setDriveLimit(70); expect(70,70,0,0);
  stopMotors();
  setDriveLimit(255);

  trimAdjustMotor(M1,INT_MAX); assert(trimMotorGet(M1)==255);
  trimAdjustMotor(M1,INT_MIN); assert(trimMotorGet(M1)==-255);
  assert(trimMotorPreview(M1,100)==0 && trimMotorPreview(M1,-100)==0);
  trimDeadbandSet(M1,INT_MAX); assert(trimDeadbandGet(M1)==255);
  trimDeadbandSet(M1,-1); assert(trimDeadbandGet(M1)==0);
  trimMotorReset(M1);
  assert(trimMotorGet(M1)==0 && trimForwardGet(M1)==0 && trimBackwardGet(M1)==0);
  trimMotorSet(M1,20); trimMotorSet(M4,-7);
  trimForwardSet(M4,11); trimBackwardSet(M4,3); trimDeadbandSet(M4,8);
  trimEnable(false); setDriveTrim(-12,7);
  assert(!trimProfileExists(0) && !trimProfileApply(0));
  before=events.size();
  trimProfileCapture(0); trimProfileCapture(7);
  trimMotorResetAll(); resetDriveTrim();
  trimEnable(true); trimMotorEnable(false);
  assert(trimProfileApply(0));
  assert(!trimEnabled() && trimMotorEnabled());
  assert(getLeftTrim()==-12 && getRightTrim()==7);
  assert(trimMotorGet(M1)==20 && trimMotorGet(M4)==-7);
  assert(trimForwardGet(M4)==11 && trimBackwardGet(M4)==3 && trimDeadbandGet(M4)==8);
  assert(events.size()==before);
  trimProfileClear(0);
  assert(!trimProfileExists(0) && !trimProfileApply(0));
  assert(trimProfileExists(7));
  trimProfileCapture(-1); trimProfileClear(8);
  assert(!trimProfileApply(8) && !trimProfileExists(-1));

  auto invalid=static_cast<MotorChannel>(255);
  before=events.size();
  trimMotorSet(invalid,20); trimForwardSet(invalid,20); trimBackwardSet(invalid,20);
  trimDeadbandSet(invalid,5); trimAdjustMotor(invalid,9); trimMotorReset(invalid);
  assert(trimMotorGet(invalid)==0 && trimForwardGet(invalid)==0 && trimBackwardGet(invalid)==0);
  assert(trimDeadbandGet(invalid)==0 && trimMotorPreview(invalid,90)==0);
  trimCalibrationBegin(invalid); trimCalibrationStep(120);
  assert(!trimCalibrationActive() && events.size()==before);

  setMotor(M2,80); setMotor(M3,90);
  trimCalibrationBegin(M1); expect(0,0,0,0);
  assert(trimCalibrationActive() && trimCalibrationMotor()==0);
  assert(!trimProfileApply(7));
  trimProfileCapture(2); assert(!trimProfileExists(2));
  motorSetLimit(M1,80);
  clockMs=UINT32_MAX-100;
  auto start=clockMs;
  events.clear();
  trimCalibrationStep(INT_MAX);
  assert(clockMs-start==300);
  expect(0,0,0,0);
  bool reached=false;
  for(const auto& e:events) {
    if(e.power!=0) { assert(e.channel==0 && e.power<=80 && e.power>0); reached=true; }
  }
  assert(reached);
  start=clockMs;
  trimCalibrationStep(0);
  assert(clockMs==start);
  trimCalibrationStop();
  assert(trimCalibrationActive());
  trimMotorSet(M1,99); trimForwardSet(M1,25);
  trimCalibrationCancel();
  assert(!trimCalibrationActive() && trimCalibrationMotor()==-1);
  assert(trimMotorGet(M1)==20 && trimForwardGet(M1)==0);
  trimCalibrationBegin(M1); trimCalibrationAccept(-10);
  assert(trimMotorGet(M1)==-10 && !trimCalibrationActive());
  trimCalibrationBegin(M1); trimMotorSet(M1,88);
  trimCalibrationBegin(M4);
  assert(trimCalibrationMotor()==3 && trimMotorGet(M1)==-10);
  trimCalibrationCancel();
  trimMotorResetAll(); resetDriveTrim(); trimEnable(true); trimMotorEnable(false);
  motorResetAllConfig();
  setDriveRamp(100);
  moveForward(100); delay(50); motorUpdate(); expect(50,50,0,0);
  stopMotors(); expect(0,0,0,0);
  motorStopAll();
  std::puts("Drive trim and calibration tests passed");
}
