#include <ESS_Motion2350Pro.h>

void setup() {
  motionBegin();  // เตรียมบอร์ดครั้งเดียว
  pinMode(20, INPUT_PULLUP);
  pinMode(0, OUTPUT);
}

void loop() {
  if (digitalRead(20) == LOW) {
    digitalWrite(0, HIGH);
  } else {
    digitalWrite(0, LOW);
  }
}
