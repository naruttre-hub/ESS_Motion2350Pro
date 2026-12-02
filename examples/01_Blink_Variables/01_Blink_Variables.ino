#include <ESS_Motion2350Pro.h>

const int ledPin = 0;
const int blinkTime = 500;
void setup() {
  motionBegin();  // เตรียมบอร์ดครั้งเดียว
  pinMode(ledPin, OUTPUT);
}

void loop() {
  digitalWrite(ledPin, HIGH);
  delay(blinkTime);
  digitalWrite(ledPin, LOW);
  delay(blinkTime);
}
