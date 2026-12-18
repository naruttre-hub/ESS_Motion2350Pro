#include "ESS_Motion2350Pro.h"

namespace {
MotorChannel wheels[] = {M1, M2, M3, M4};
uint8_t wheelCount = 4;
int leftTrim = 0;
int rightTrim = 0;

int boundedPower(int power) {
  return constrain(power, -255, 255);
}

int forwardPower(int speed, int trim) {
  if (speed <= 0) return 0;
  int power = constrain(speed, 0, 255) + trim;
  return constrain(power, 0, 255);
}

void configureDrive(const MotorChannel* next, uint8_t count) {
  for (uint8_t i = 0; i < count; ++i) {
    if (next[i] > M4) return;
    for (uint8_t j = 0; j < i; ++j) {
      if (next[i] == next[j]) return;
    }
  }
  stopMotors();
  wheelCount = count;
  for (uint8_t i = 0; i < count; ++i) wheels[i] = next[i];
  stopMotors();
}

void timedDrive(int left, int right, int duration) {
  if (duration > 0 && (left || right)) {
    drive(left, right);
    const uint32_t started = static_cast<uint32_t>(millis());
    bool ramping = false;
    for (int i = 0; i < 4; ++i) {
      if (motorIsRamping(static_cast<MotorChannel>(i))) ramping = true;
    }
    if (!ramping) {
      delay(duration);
    } else {
      while (static_cast<uint32_t>(millis()) - started < static_cast<uint32_t>(duration)) {
        motorUpdate();
        delay(1);
      }
    }
  }
  stopMotors();
}

void timedDirection(int speed, int leftSign, int rightSign, int duration) {
  timedDrive(leftSign * forwardPower(speed, leftTrim),
             rightSign * forwardPower(speed, rightTrim), duration);
}
}

void setDrive2WD(MotorChannel left, MotorChannel right) {
  const MotorChannel next[] = {left, right};
  configureDrive(next, 2);
}

void setDrive4WD(MotorChannel fl, MotorChannel fr, MotorChannel rl, MotorChannel rr) {
  const MotorChannel next[] = {fl, fr, rl, rr};
  configureDrive(next, 4);
}

void setDriveTrim(int left, int right) {
  leftTrim = boundedPower(left);
  rightTrim = boundedPower(right);
}

void drive(int leftPower, int rightPower) {
  for (uint8_t i = 0; i < wheelCount; ++i) {
    setMotor(wheels[i], i % 2 == 0 ? leftPower : rightPower);
  }
}

void stopMotors() { drive(0, 0); }

void moveForward(int speed) {
  drive(forwardPower(speed, leftTrim), forwardPower(speed, rightTrim));
}

void moveForward(int leftSpeed, int rightSpeed) {
  drive(forwardPower(leftSpeed, 0), forwardPower(rightSpeed, 0));
}

void moveForward_time(int leftSpeed, int rightSpeed, int time_ms) {
  timedDrive(forwardPower(leftSpeed, 0), forwardPower(rightSpeed, 0), time_ms);
}

void moveForward_time(int speed, int time_ms) { timedDirection(speed, 1, 1, time_ms); }
void moveBackward_time(int speed, int time_ms) { timedDirection(speed, -1, -1, time_ms); }
void turnLeft_time(int speed, int time_ms) { timedDirection(speed, -1, 1, time_ms); }
void turnRight_time(int speed, int time_ms) { timedDirection(speed, 1, -1, time_ms); }
void pivotLeft_time(int speed, int time_ms) { timedDirection(speed, 0, 1, time_ms); }
void pivotRight_time(int speed, int time_ms) { timedDirection(speed, 1, 0, time_ms); }
