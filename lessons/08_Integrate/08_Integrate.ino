#include <CytronMotorDriver.h>
CytronMD M1(PWM_PWM, 8, 9);
CytronMD M2(PWM_PWM, 10, 11);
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
void stopMotors() {
  M1.setSpeed(0);
  M2.setSpeed(0);
}
void moveForward_time(int leftSpeed, int rightSpeed, int time_ms) {
  M1.setSpeed(constrain(leftSpeed, 0, 255));
  M2.setSpeed(constrain(rightSpeed, 0, 255));
  delay(time_ms);
  stopMotors();
}

void setup() {
  stopMotors();
  pinMode(buttonPin, INPUT_PULLUP);
  myServo.attach(7);
  myServo.write(readyAngle);
}
void loop() {
  waitSW_20();
  moveForward_time(100, 100, 1000);
  kickCube();
}
