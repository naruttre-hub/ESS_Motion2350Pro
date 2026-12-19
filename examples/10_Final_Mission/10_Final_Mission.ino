#include <ESS_Motion2350Pro.h>

// MG90S cube kicker: calibrate 45–150 degrees without the horn first.
// Release only if the mechanism can safely rest without holding torque.
const int servoPin = 7;
const int readyAngle = 150;
const int kickAngle = 45;

void kickCube() {
  servoAttach(servoPin, readyAngle);
  if (!servoAttached(servoPin)) {
    pinMode(servoPin, OUTPUT);
    digitalWrite(servoPin, LOW);
    return;
  }
  servoWrite(servoPin, readyAngle);
  delay(700);
  servoWrite(servoPin, kickAngle);
  delay(500);
  servoWrite(servoPin, readyAngle);
  delay(700);
  servoDetach(servoPin); // Stops pulses and drives the signal LOW.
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

bool moveUntilBlackLocal(int leftSpeed, int rightSpeed) {
  stopMotors();
  if (!calibrationReady()) return false;
  unsigned long start = millis();
  setMotor(M1, constrain(leftSpeed, 0, 255));
  setMotor(M2, constrain(rightSpeed, 0, 255));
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
  motionBegin();  // เตรียมบอร์ดครั้งเดียว
  setDrive2WD(M1, M2);  // รถตัวอย่างใช้ล้อซ้ายและขวา
  stopMotors();
  pinMode(servoPin, OUTPUT);
  digitalWrite(servoPin, LOW); // No pulses while waiting.
}
void loop() {
  waitSW_20();
  if (moveUntilBlackLocal(100, 100)) {
    kickCube();
  }
  stopMotors();
}
