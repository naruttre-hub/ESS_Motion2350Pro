#include <ESS_Motion2350Pro.h>

void setup() {
  motionBegin();  // เตรียมบอร์ดครั้งเดียว
  setDrive2WD(M1, M2);  // รถตัวอย่างใช้ล้อซ้ายและขวา
  setMotor(M1, 0);
  setMotor(M2, 0);
  pinMode(20, INPUT_PULLUP);
}
void loop() {
  if (digitalRead(20) == LOW) {
    setMotor(M1, 100);
    setMotor(M2, 150);
  } else {
    setMotor(M1, 0);
    setMotor(M2, 0);
  }
}
