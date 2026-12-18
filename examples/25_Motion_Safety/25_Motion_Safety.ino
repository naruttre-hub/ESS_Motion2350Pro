#include <ESS_Motion2350Pro.h>

// Lift wheels before testing. GP21 is a software-polled stop button.
// GP20 is used to start. Not a certified emergency stop.
void setup() {
  motionBegin();
  setDrive2WD(M1,M2);
  setDriveLimit(100);
  emergencySetButton(21);
  emergencyEnable(true);
  motionSetTimeout(300);
}
void loop() {
  motionUpdate();
  if (emergencyActive()) {
    stopMotors();
    return;
  }
  if (!motionEnabled()) return;
  if (digitalRead(20)==LOW) {
    moveForward(80);
  } else {
    stopMotors();
  }
  delay(1);
}
