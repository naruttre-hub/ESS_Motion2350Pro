#pragma once
#include <Arduino.h>

enum MotorChannel : uint8_t { M1, M2, M3, M4 };

void motionBegin();
const char* motionVersion();
void setMotor(MotorChannel motor, int power);
void setDrive2WD(MotorChannel left, MotorChannel right);
void setDrive4WD(MotorChannel fl, MotorChannel fr, MotorChannel rl, MotorChannel rr);
void setDriveTrim(int leftTrim, int rightTrim);
void stopMotors();
void drive(int leftPower, int rightPower);
void moveForward(int speed);
void moveForward(int leftSpeed, int rightSpeed);
void moveForward_time(int speed, int time_ms);
void moveForward_time(int leftSpeed, int rightSpeed, int time_ms);
void moveBackward_time(int speed, int time_ms);
void turnLeft_time(int speed, int time_ms);
void turnRight_time(int speed, int time_ms);
void pivotLeft_time(int speed, int time_ms);
void pivotRight_time(int speed, int time_ms);
void waitSW_20();
void waitSW_21();
int lineReadLeft();
int lineReadRight();
void servoAttach(int pin);
void servoWrite(int pin, int angle);
void servoDetach(int pin);
bool servoAttached(int pin);

// Digital output: external active-HIGH LEDs on GP0–GP7.
void ledOn(int pin);
void ledOff(int pin);
void ledToggle(int pin);
void ledBlink(int pin, uint32_t ms);
void ledBlink(int pin, uint32_t onMs, uint32_t offMs, int count);
void ledWrite(int pin, bool on);
bool ledState(int pin);
void ledPulse(int pin, uint32_t ms);
void ledBlinkStart(int pin, uint32_t onMs, uint32_t offMs);
void ledBlinkStop(int pin);
bool ledBlinkActive(int pin);
void ledUpdate();
void ledOnAll();
void ledOffAll();
