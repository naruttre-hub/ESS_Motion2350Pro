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
// Black-line stop: GP26/GP27, ADC 12-bit, black on either side.
void lineSetThreshold(int leftThreshold, int rightThreshold);
void lineSetBlackHigh(bool on);
bool moveUntilBlack(int leftSpeed, int rightSpeed);
bool moveUntilBlack(int leftSpeed, int rightSpeed, uint32_t timeoutMs);
void servoAttach(int pin);
// Attach with a defined first position (degrees, clamped to 0–180).
void servoAttach(int pin, int initialAngle);
void servoWrite(int pin, int angle);
void servoDetach(int pin);
bool servoAttached(int pin);

// Sound & Buzzer (onboard GP22). Timed calls are blocking.
void beep();
void beep(uint32_t hz, uint32_t ms);
void buzzerOn();
void buzzerOff();
void buzzerTone(uint32_t hz);
void buzzerTone(uint32_t hz, uint32_t ms);
void buzzerSetFrequency(uint32_t hz);
int buzzerFrequency();
bool buzzerIsActive();
void soundClick();
void soundOK();
void soundError();
void soundStart();
void soundFinish();
void soundWarning();
void soundNote(uint32_t hz, uint32_t ms);
void soundRest(uint32_t ms);
void soundRepeat(uint32_t hz, uint32_t onMs, uint32_t offMs, int count);
