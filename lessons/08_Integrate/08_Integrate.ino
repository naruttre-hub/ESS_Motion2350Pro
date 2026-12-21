#include <CytronMotorDriver.h>
CytronMD M1(PWM_PWM, 8, 9);
CytronMD M2(PWM_PWM, 10, 11);
#include <Servo.h>
Servo myServo;
// MG90S cube kicker: calibrate 45–150 degrees without the horn first.
// Release only if the mechanism can safely rest without holding torque.
const int servoPin = 7;
const int readyAngle = 150;
const int kickAngle = 45;

void kickCube() {
  myServo.attach(servoPin, 1000, 2000, 1000 + ((1000 * readyAngle + 90) / 180));
  if (!myServo.attached()) {
    pinMode(servoPin, OUTPUT);
    digitalWrite(servoPin, LOW);
    return;
  }
  myServo.write(readyAngle);
  delay(700);
  myServo.write(kickAngle);
  delay(500);
  myServo.write(readyAngle);
  delay(700);
  myServo.detach();
  pinMode(servoPin, OUTPUT);
  digitalWrite(servoPin, LOW);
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
  pinMode(servoPin, OUTPUT);
  digitalWrite(servoPin, LOW); // No pulses while waiting.
}
void loop() {
  waitSW_20();
  moveForward_time(100, 100, 1000);
  kickCube();
}
