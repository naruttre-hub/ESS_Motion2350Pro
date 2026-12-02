#include <ESS_Motion2350Pro.h>

const int buttonPin = 20;

void setup() {
  motionBegin();  // เตรียมบอร์ดครั้งเดียว
  setDrive2WD(M1, M2);  // รถตัวอย่างใช้ล้อซ้ายและขวา
  setDriveTrim(-5, 0);  // ใช้กับคำสั่งที่ระบุกำลังค่าเดียว
  pinMode(buttonPin, INPUT_PULLUP);
  stopMotors();
}
void loop() {
  waitSW_20();
  moveForward_time(150, 150, 1000);
}
