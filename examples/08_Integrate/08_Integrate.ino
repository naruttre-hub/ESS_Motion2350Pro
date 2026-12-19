#include <ESS_Motion2350Pro.h>

// MG90S cube kicker: calibrate 45–150 degrees without the horn first.
// Release only if the mechanism can safely rest without holding torque.
const int servoPin = 7;
const int readyAngle = 150;
const int kickAngle = 45;

void kickCube() {
  servoAttach(servoPin, readyAngle);
  if (!servoAttached(servoPin)) {
    pinMode(servoPin, OUTPUT);
    digitalWrite(servoPin, LOW);
    return;
  }
  servoWrite(servoPin, readyAngle);
  delay(700);
  servoWrite(servoPin, kickAngle);
  delay(500);
  servoWrite(servoPin, readyAngle);
  delay(700);
  servoDetach(servoPin); // Stops pulses and drives the signal LOW.
}
void setup() {
  motionBegin();  // เตรียมบอร์ดครั้งเดียว
  setDrive2WD(M1, M2);  // รถตัวอย่างใช้ล้อซ้ายและขวา
  stopMotors();
  pinMode(servoPin, OUTPUT);
  digitalWrite(servoPin, LOW); // No pulses while waiting.
}
void loop() {
  waitSW_20();
  moveForward_time(100, 100, 1000);
  kickCube();
}
