#include <CytronMotorDriver.h>
CytronMD M1(PWM_PWM, 8, 9);
CytronMD M2(PWM_PWM, 10, 11);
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

void moveBackward_time(int speed, int time_ms) {
  M1.setSpeed(-constrain(speed, 0, 255));
  M2.setSpeed(-constrain(speed, 0, 255));
  delay(time_ms);
  stopMotors();
}

void turnLeft_time(int speed, int time_ms) {
  M1.setSpeed(-constrain(speed, 0, 255));
  M2.setSpeed(constrain(speed, 0, 255));
  delay(time_ms);
  stopMotors();
}

void turnRight_time(int speed, int time_ms) {
  M1.setSpeed(constrain(speed, 0, 255));
  M2.setSpeed(-constrain(speed, 0, 255));
  delay(time_ms);
  stopMotors();
}

void pivotLeft_time(int speed, int time_ms) {
  M1.setSpeed(0);
  M2.setSpeed(constrain(speed, 0, 255));
  delay(time_ms);
  stopMotors();
}

void pivotRight_time(int speed, int time_ms) {
  M1.setSpeed(constrain(speed, 0, 255));
  M2.setSpeed(0);
  delay(time_ms);
  stopMotors();
}
const int leftTrim = -5;
const int rightTrim = 0;

void moveForward_time(int speed, int time_ms) {
  if (speed <= 0) {
    stopMotors();
    return;
  }
  int leftSpeed = constrain(speed + leftTrim, 0, 255);
  int rightSpeed = constrain(speed + rightTrim, 0, 255);
  moveForward_time(leftSpeed, rightSpeed, time_ms);
}

void setup() {
  pinMode(buttonPin, INPUT_PULLUP);
  stopMotors();
}
void loop() {
  waitSW_20();
  moveForward_time(150, 150, 1000);
}
