#include <ESS_Motion2350Pro.h>

const int buttonPin = 20;
const int ledPin = 0;
void setup() {
  motionBegin();  // เตรียมบอร์ดครั้งเดียว
  pinMode(buttonPin, INPUT_PULLUP);
  pinMode(ledPin, OUTPUT);
}
void loop() {
  bool isPressed = (digitalRead(buttonPin) == LOW);
  if (isPressed) {
    digitalWrite(ledPin, HIGH);
  } else {
    digitalWrite(ledPin, LOW);
  }
}
