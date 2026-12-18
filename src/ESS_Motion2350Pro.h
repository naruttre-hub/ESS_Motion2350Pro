#pragma once
#include <Arduino.h>

enum MotorChannel : uint8_t { M1, M2, M3, M4 };

void motionBegin();
const char* motionVersion();
// Individual motor channels (signed power -255..255).
void setMotor(MotorChannel motor, int power);
void setMotors(int p1, int p2, int p3, int p4);
void motorStop(MotorChannel motor);
void motorStopAll();
// Provisional brake aliases: immediate zero output, not verified active brake.
void motorBrake(MotorChannel motor);
void motorBrakeAll();
void motorSetReverse(MotorChannel motor, bool on);
bool motorGetReverse(MotorChannel motor);
void motorSetLimit(MotorChannel motor, int limit);
int motorGetLimit(MotorChannel motor);
void motorSetRamp(MotorChannel motor, uint32_t ms);
uint32_t motorGetRamp(MotorChannel motor);
int motorTarget(MotorChannel motor);
int motorOutput(MotorChannel motor);
void motorForward(MotorChannel motor, int speed);
void motorBackward(MotorChannel motor, int speed);
bool motorIsRunning(MotorChannel motor);
bool motorIsRamping(MotorChannel motor);
void motorUpdate();
void motorRun_time(MotorChannel motor, int power, int time_ms);
void motorResetConfig(MotorChannel motor);
void motorResetAllConfig();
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
