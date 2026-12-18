#include "ESS_Motion2350Pro.h"
#include "MotorInternal.h"
#include "SafetyInternal.h"

namespace {
MotorChannel wheels[] = {M1, M2, M3, M4};
uint8_t wheelCount = 4;
int driveLimit = 255;
uint32_t driveRamp = 0;

int boundedPower(int power) {
  return constrain(power, -255, 255);
}

int forwardPower(int speed, int trim) {
  if (speed <= 0) return 0;
  int power = constrain(speed, 0, 255) + trim;
  return constrain(power, 0, 255);
}

void applyDriveConstraints() {
  for (uint8_t i = 0; i < wheelCount; ++i)
    ess_detail::configureDriveMotor(wheels[i], driveLimit, driveRamp);
}

void configureDrive(const MotorChannel* next, uint8_t count) {
  for (uint8_t i = 0; i < count; ++i) {
    if (next[i] > M4) return;
    for (uint8_t j = 0; j < i; ++j) {
      if (next[i] == next[j]) return;
    }
  }
  stopMotors();
  for (uint8_t i = 0; i < wheelCount; ++i)
    ess_detail::configureDriveMotor(wheels[i], 255, 0);
  wheelCount = count;
  for (uint8_t i = 0; i < count; ++i) wheels[i] = next[i];
  stopMotors();
  applyDriveConstraints();
}

void timedDrive(int left, int right, int duration) {
  if (duration > 0 && (left || right)) {
    drive(left, right);
    const uint32_t started = static_cast<uint32_t>(millis());
    bool ramping = false;
    for (int i = 0; i < 4; ++i) {
      if (motorIsRamping(static_cast<MotorChannel>(i))) ramping = true;
    }
    if (!ramping && !ess_detail::safetyMonitoring()) {
      delay(duration);
    } else {
      while (static_cast<uint32_t>(millis()) - started < static_cast<uint32_t>(duration)) {
        motorUpdate();
        if (!motionEnabled()) break;
        delay(1);
      }
    }
  }
  stopMotors();
}

void driveDirection(int speed, int leftSign, int rightSign) {
  drive(leftSign * trimPreviewLeft(speed),
        rightSign * trimPreviewRight(speed));
}

void timedDirection(int speed, int leftSign, int rightSign, int duration) {
  timedDrive(leftSign * trimPreviewLeft(speed),
             rightSign * trimPreviewRight(speed), duration);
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

void drive(int leftPower, int rightPower) {
  for (uint8_t i = 0; i < wheelCount; ++i) {
    setMotor(wheels[i], i % 2 == 0 ? leftPower : rightPower);
  }
}

bool motionIsMoving() {
  for (uint8_t i=0;i<wheelCount;++i) if (motorOutput(wheels[i])!=0) return true;
  return false;
}

void stopMotors() { drive(0, 0); }

void moveForward(int speed) {
  drive(trimPreviewLeft(speed), trimPreviewRight(speed));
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

void moveBackward(int speed) { driveDirection(speed, -1, -1); }
void moveBackward(int leftSpeed, int rightSpeed) {
  drive(-forwardPower(leftSpeed, 0), -forwardPower(rightSpeed, 0));
}
void moveBackward_time(int leftSpeed, int rightSpeed, int time_ms) {
  timedDrive(-forwardPower(leftSpeed, 0), -forwardPower(rightSpeed, 0), time_ms);
}

void turnLeft(int speed) { driveDirection(speed, -1, 1); }
void turnRight(int speed) { driveDirection(speed, 1, -1); }
void pivotLeft(int speed) { driveDirection(speed, 0, 1); }
void pivotRight(int speed) { driveDirection(speed, 1, 0); }

void arcLeft(int inner, int outer) {
  drive(forwardPower(inner, 0), forwardPower(outer, 0));
}
void arcRight(int inner, int outer) {
  drive(forwardPower(outer, 0), forwardPower(inner, 0));
}

void drive_time(int leftPower, int rightPower, int time_ms) {
  timedDrive(boundedPower(leftPower), boundedPower(rightPower), time_ms);
}

void brakeMotors() {
  // Provisional zero-output brake, same limitation as motorBrake().
  for (uint8_t i = 0; i < wheelCount; ++i) motorBrake(wheels[i]);
}

void setDriveLimit(int limit) {
  driveLimit = constrain(limit, 0, 255);
  applyDriveConstraints();
}
int getDriveLimit() { return driveLimit; }

void setDriveRamp(uint32_t ms) {
  driveRamp = ms;
  applyDriveConstraints();
}
uint32_t getDriveRamp() { return driveRamp; }
