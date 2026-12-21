#include <ESS_Motion2350Pro.h>

// MG90S cube kicker: calibrate 45–150 degrees without the horn first.
// Release only if the mechanism can safely rest without holding torque.
const int servoPin = 7;
const int readyAngle = 150;
const int kickAngle = 45;

void kickCube() {
  servoAttach(servoPin, readyAngle);
  if (!servoAttached(servoPin)) {
    ledOff(servoPin);
    return;
  }
  servoWrite(servoPin, readyAngle);
  delay(700);
  servoWrite(servoPin, kickAngle);
  delay(500);
  servoWrite(servoPin, readyAngle);
  delay(700);
  servoDetach(servoPin);
  // The ownership manager releases GP7 as INPUT. Drive it LOW only via the LED owner.
  ledOff(servoPin);
}
const int leftThreshold = -1;
const int rightThreshold = -1;

void setup() {
  motionBegin();  // เตรียมบอร์ดครั้งเดียว
  setDrive2WD(M1, M2);  // รถตัวอย่างใช้ล้อซ้ายและขวา
  stopMotors();
  lineSetThreshold(leftThreshold, rightThreshold);
  lineSetBlackHigh(false);
  ledOff(servoPin);
}
void loop() {
  waitSW_20();
  if (moveUntilBlack(100, 100)) {
    kickCube();
  }
  stopMotors();
}
