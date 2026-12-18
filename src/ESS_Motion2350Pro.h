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

// Onboard NeoPixel RGB LEDs, GP23, indices 0 and 1.
void rgbSet(int index, int r, int g, int b);
void rgbAll(int r, int g, int b);
void rgbOff(int index);
void rgbOffAll();
void rgbBrightness(int percent);
int rgbGetBrightness();
uint32_t rgbGetColor(int index);
void rgbFill(int first, int count, int r, int g, int b);
void rgbClear();
void rgbShow();
void rgbSetPacked(int index, uint32_t color);
void rgbBlink(int index, uint32_t color, uint32_t ms, int count);
void rgbFade(int index, uint32_t color, uint32_t ms);
void rgbRainbow(uint32_t ms);
void rgbStatus(int status);
