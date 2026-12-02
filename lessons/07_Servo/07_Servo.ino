#include <Servo.h>
Servo myServo;
const int readyAngle = 45;
const int kickAngle = 135;

void kickCube() {
  myServo.write(kickAngle);
  delay(500);
  myServo.write(readyAngle);
  delay(500);
}
const int buttonPin = 20;

void waitSW_20() {
  while (true) {
    while (digitalRead(buttonPin) == HIGH) delay(5);
    delay(20);
    if (digitalRead(buttonPin) == LOW) break;
  }
  while (true) {
    while (digitalRead(buttonPin) == LOW) delay(5);
    delay(20);
    if (digitalRead(buttonPin) == HIGH) break;
  }
}

void setup() {
  pinMode(buttonPin, INPUT_PULLUP);
  myServo.attach(7);
  myServo.write(readyAngle);
}
void loop() {
  waitSW_20();
  kickCube();
}
