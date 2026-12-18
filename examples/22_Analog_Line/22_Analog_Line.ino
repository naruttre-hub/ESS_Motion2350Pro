#include <ESS_Motion2350Pro.h>

// Two 3.3 V-compatible analog sensors on GP26 and GP27.
// Lift the wheels for the first test. This sketch only reads sensors.
void setup() {
  motionBegin();
  Serial.begin(115200);
  lineSetPins(26,27);
  Serial.println("Place BOTH sensors on white; press GP20.");
  waitSW_20();
  lineCaptureWhite();
  Serial.println("Place BOTH sensors on black; press GP20.");
  waitSW_20();
  lineCaptureBlack();
  if (lineApplyCalibration()) {
    Serial.print("Left threshold: ");
    Serial.println(lineThresholdLeft());
    Serial.print("Right threshold: ");
    Serial.println(lineThresholdRight());
  } else {
    Serial.println("Calibration rejected. Reset and retry.");
  }
}
void loop() {
  Serial.print(lineReadLeft());
  Serial.print(", ");
  Serial.print(lineReadRight());
  Serial.print(" | mask: ");
  Serial.println(lineMask());
  delay(100);
}
