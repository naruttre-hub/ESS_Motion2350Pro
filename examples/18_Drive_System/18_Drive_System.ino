#include <ESS_Motion2350Pro.h>

// Lift wheels clear of the floor before initial testing.
// Adjust the wheel map and orientation for the robot.
void setup() {
  motionBegin();
  motorResetAllConfig();
  setDrive2WD(M1, M2);
  setDriveTrim(0, 0);
  setDriveLimit(120);
  setDriveRamp(200);
}

void loop() {
  waitSW_20();
  moveForward_time(100, 600);
  delay(250);
  turnLeft_time(80, 400);
  delay(250);
  moveBackward_time(90, 100, 600);
  delay(250);
  drive_time(40, 100, 500);
  stopMotors();
}
