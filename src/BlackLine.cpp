#include "ESS_Motion2350Pro.h"

namespace ess_detail {
void driveForwardTrimmed(int leftSpeed, int rightSpeed);
}

namespace {
int leftThreshold = -1;
int rightThreshold = -1;
bool blackHigh = false;

bool validThreshold(int value) {
  return value >= 0 && value <= 4095;
}

bool blackDetected() {
  const int left = lineReadLeft();
  const int right = lineReadRight();
  return blackHigh ? (left >= leftThreshold || right >= rightThreshold)
                   : (left <= leftThreshold || right <= rightThreshold);
}
}

void lineSetThreshold(int left, int right) {
  // Invalid calibration clears both values, so stale thresholds cannot move the robot.
  if (!validThreshold(left) || !validThreshold(right)) {
    leftThreshold = rightThreshold = -1;
    return;
  }
  leftThreshold = left;
  rightThreshold = right;
}

void lineSetBlackHigh(bool on) { blackHigh = on; }

bool moveUntilBlack(int leftSpeed, int rightSpeed) {
  return moveUntilBlack(leftSpeed, rightSpeed, 3000);
}

bool moveUntilBlack(int leftSpeed, int rightSpeed, uint32_t timeoutMs) {
  stopMotors();
  if (!validThreshold(leftThreshold) || !validThreshold(rightThreshold) || timeoutMs == 0)
    return false;
  // Do not energize the motors if a sensor is already on black.
  if (blackDetected()) return true;

  const uint32_t start = static_cast<uint32_t>(millis());
  ess_detail::driveForwardTrimmed(leftSpeed, rightSpeed);
  while (true) {
    const uint32_t elapsed = static_cast<uint32_t>(millis()) - start;
    if (elapsed >= timeoutMs) break;
    if (blackDetected()) {
      stopMotors();
      return true;
    }
    const uint32_t remaining = timeoutMs - elapsed;
    delay(remaining < 5 ? remaining : 5);
  }
  stopMotors();
  return false;
}
