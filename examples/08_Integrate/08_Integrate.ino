#include <ESS_Motion2350Pro.h>

const int readyAngle = 45;
const int kickAngle = 135;

void kickCube() {
  servoWrite(7, kickAngle);
  delay(500);
  servoWrite(7, readyAngle);
  delay(500);
}
const int buttonPin = 20;

void setup() {
  motionBegin();  // เตรียมบอร์ดครั้งเดียว
  setDrive2WD(M1, M2);  // รถตัวอย่างใช้ล้อซ้ายและขวา
  stopMotors();
  pinMode(buttonPin, INPUT_PULLUP);
  servoAttach(7);
  servoWrite(7, readyAngle);
}
void loop() {
  waitSW_20();
  moveForward_time(100, 100, 1000);
  kickCube();
}
