#include <ESS_Motion2350Pro.h>

// Lift the wheels for the first test; use an open test area afterward.
// Compare two short, low-power runs. Adjust trim from your observations.
void setup() {
  motionBegin();
  setDrive2WD(M1, M2);
  setDriveLimit(120);
  setDriveRamp(0);
  trimMotorEnable(false);
  trimEnable(true);
  resetDriveTrim();
  trimProfileCapture(0);

  setDriveTrim(-10, 0);
  trimProfileCapture(1);
  trimProfileApply(0);
  Serial.begin(115200);
}

void loop() {
  waitSW_20();
  trimProfileApply(0);
  Serial.println("Without side trim");
  moveForward_time(100, 700);

  waitSW_20();
  trimProfileApply(1);
  Serial.print("With side trim: ");
  Serial.print(trimPreviewLeft(100));
  Serial.print(", ");
  Serial.println(trimPreviewRight(100));
  moveForward_time(100, 700);
  stopMotors();
}
