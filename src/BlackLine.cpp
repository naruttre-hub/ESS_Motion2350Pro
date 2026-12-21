#include "ESS_Motion2350Pro.h"

namespace {
bool thresholdsReady() {
  const int maximum = (1 << adcGetResolution()) - 1;
  return lineThresholdLeft() >= 0 && lineThresholdLeft() <= maximum &&
         lineThresholdRight() >= 0 && lineThresholdRight() <= maximum;
}
}

bool moveUntilBlack(int leftSpeed, int rightSpeed) {
  return moveUntilBlack(leftSpeed, rightSpeed, 3000);
}

bool moveUntilBlack(int leftSpeed, int rightSpeed, uint32_t timeoutMs) {
  stopMotors();
  safetyPoll();
  if (!motionEnabled() || !thresholdsReady() || timeoutMs == 0) return false;
  if (lineBlackAny()) {
    safetyPoll();
    return motionEnabled();
  }
  const uint32_t start = static_cast<uint32_t>(millis());
  drive(trimPreviewLeft(leftSpeed), trimPreviewRight(rightSpeed));
  while (true) {
    // Poll before advancing ramp and before accepting a line detection.
    motorUpdate();
    if (!motionEnabled() || !thresholdsReady()) break;
    const uint32_t elapsed = static_cast<uint32_t>(millis()) - start;
    if (elapsed >= timeoutMs) break;
    if (lineBlackAny()) {
      safetyPoll();
      const bool detected = motionEnabled();
      stopMotors();
      return detected;
    }
    const uint32_t remaining = timeoutMs - elapsed;
    delay(remaining < 5 ? remaining : 5);
  }
  stopMotors();
  return false;
}
