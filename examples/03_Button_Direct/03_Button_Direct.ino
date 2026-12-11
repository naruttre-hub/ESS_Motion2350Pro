#include <ESS_Motion2350Pro.h>

void setup() {
  motionBegin();  // เตรียมบอร์ดและตั้งค่าปุ่ม GP20 ครั้งเดียว
  pinMode(0, OUTPUT);
}

void loop() {
  if (digitalRead(20) == LOW) {
    digitalWrite(0, HIGH);
  } else {
    digitalWrite(0, LOW);
  }
}
