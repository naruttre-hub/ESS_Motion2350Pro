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
  // The ownership manager releases GP7 as INPUT. Use the external LED API to keep it LOW.
  ledOff(servoPin);
}
void setup() {
  motionBegin();  // เตรียมบอร์ดครั้งเดียว
  ledOff(servoPin);
}
void loop() {
  waitSW_20();
  kickCube();
}
