#pragma once
#include <Arduino.h>

enum MotorChannel : uint8_t { M1, M2, M3, M4 };

void motionBegin();
const char* motionVersion();

// Timing (slots 0–7)
void wait(uint32_t ms);
void wait_us(uint32_t us);
void timerStart(int slot);
uint32_t timerRead(int slot);
void timerReset(int slot);
bool timerElapsed(int slot, uint32_t ms);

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
