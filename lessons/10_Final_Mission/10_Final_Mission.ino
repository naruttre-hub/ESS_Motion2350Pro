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
const int leftSensorPin = 26;
const int rightSensorPin = 27;
// แก้เกณฑ์จากผลทดลองบท 05 ก่อนวิ่ง
const int leftThreshold = -1;
const int rightThreshold = -1;
// true เมื่อค่าพื้นดำต่ำกว่าพื้นขาว
const bool leftBlackIsLow = true;
const bool rightBlackIsLow = true;

bool calibrationReady() {
  return leftThreshold >= 0 && leftThreshold <= 4095
      && rightThreshold >= 0 && rightThreshold <= 4095;
}

bool isBlack(int pin, int threshold, bool blackIsLow) {
  int value = analogRead(pin);
  return blackIsLow ? value <= threshold : value >= threshold;
}

bool moveUntilBlack(int leftSpeed, int rightSpeed) {
  stopMotors();
  if (!calibrationReady()) return false;
  unsigned long start = millis();
  M1.setSpeed(constrain(leftSpeed, 0, 255));
  M2.setSpeed(constrain(rightSpeed, 0, 255));
  while (millis() - start < 3000UL) {
    bool left = isBlack(leftSensorPin, leftThreshold, leftBlackIsLow);
    bool right = isBlack(rightSensorPin, rightThreshold, rightBlackIsLow);
    if (left || right) {
      stopMotors();
      return true;
    }
    delay(5);
  }
  stopMotors();
  return false;
}

void setup() {
  stopMotors();
  pinMode(buttonPin, INPUT_PULLUP);
  analogReadResolution(12);
  myServo.attach(7);
  myServo.write(readyAngle);
}
void loop() {
  waitSW_20();
  if (moveUntilBlack(100, 100)) {
    kickCube();
  }
  stopMotors();
}
