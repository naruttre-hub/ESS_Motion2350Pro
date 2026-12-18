#include "ESS_Motion2350Pro.h"
#include "MotorInternal.h"

namespace {
constexpr int profileCount = 8;
constexpr int calibrationMaxPower = 120;
constexpr uint32_t calibrationPulseMs = 300;

struct ChannelTrim {
  int general = 0;
  int forward = 0;
  int backward = 0;
  int deadband = 0;
};

struct TrimSettings {
  int left = 0;
  int right = 0;
  bool sideEnabled = true;
  bool channelEnabled = false;
  ChannelTrim channel[4];
};

struct Profile {
  bool exists = false;
  TrimSettings settings;
};

TrimSettings settings;
Profile profiles[profileCount];
int calibrationChannel = -1;
ChannelTrim savedChannel;

bool valid(MotorChannel motor) { return motor <= M4; }
bool validSlot(int slot) { return slot >= 0 && slot < profileCount; }

int clampValue(int64_t value, int low, int high) {
  return value < low ? low : value > high ? high : static_cast<int>(value);
}

int clampTrim(int64_t value) { return clampValue(value, -255, 255); }

int sidePreview(int speed, int trim) {
  if (speed <= 0) return 0;
  const int magnitude = clampValue(speed, 0, 255);
  return clampValue(magnitude + (settings.sideEnabled ? trim : 0), 0, 255);
}
}

void setDriveTrim(int leftTrim, int rightTrim) {
  settings.left = clampTrim(leftTrim);
  settings.right = clampTrim(rightTrim);
}
int getLeftTrim() { return settings.left; }
int getRightTrim() { return settings.right; }
void resetDriveTrim() { setDriveTrim(0, 0); }
void setLeftTrim(int trim) { settings.left = clampTrim(trim); }
void setRightTrim(int trim) { settings.right = clampTrim(trim); }
void trimEnable(bool on) { settings.sideEnabled = on; }
bool trimEnabled() { return settings.sideEnabled; }
int trimPreviewLeft(int speed) { return sidePreview(speed, settings.left); }
int trimPreviewRight(int speed) { return sidePreview(speed, settings.right); }

void trimMotorSet(MotorChannel motor, int trim) {
  if (valid(motor)) settings.channel[motor].general = clampTrim(trim);
}
int trimMotorGet(MotorChannel motor) {
  return valid(motor) ? settings.channel[motor].general : 0;
}
void trimMotorReset(MotorChannel motor) {
  if (valid(motor)) settings.channel[motor] = ChannelTrim{};
}
void trimMotorResetAll() {
  for (int n = 0; n < 4; ++n) trimMotorReset(static_cast<MotorChannel>(n));
}
void trimMotorEnable(bool on) { settings.channelEnabled = on; }
bool trimMotorEnabled() { return settings.channelEnabled; }
void trimForwardSet(MotorChannel motor, int trim) {
  if (valid(motor)) settings.channel[motor].forward = clampTrim(trim);
}
void trimBackwardSet(MotorChannel motor, int trim) {
  if (valid(motor)) settings.channel[motor].backward = clampTrim(trim);
}
int trimForwardGet(MotorChannel motor) {
  return valid(motor) ? settings.channel[motor].forward : 0;
}
int trimBackwardGet(MotorChannel motor) {
  return valid(motor) ? settings.channel[motor].backward : 0;
}
void trimDeadbandSet(MotorChannel motor, int limit) {
  if (valid(motor)) settings.channel[motor].deadband = clampValue(limit, 0, 255);
}
int trimDeadbandGet(MotorChannel motor) {
  return valid(motor) ? settings.channel[motor].deadband : 0;
}

int trimMotorPreview(MotorChannel motor, int power) {
  if (!valid(motor)) return 0;
  const int bounded = clampTrim(power);
  if (!settings.channelEnabled || bounded == 0) return bounded;
  const ChannelTrim& c = settings.channel[motor];
  const int magnitude = bounded < 0 ? -bounded : bounded;
  if (magnitude <= c.deadband) return 0;
  const int directional = bounded > 0 ? c.forward : c.backward;
  const int adjusted = clampValue(magnitude + c.general + directional, 0, 255);
  return bounded > 0 ? adjusted : -adjusted;
}

void trimCalibrationBegin(MotorChannel motor) {
  if (!valid(motor)) return;
  if (trimCalibrationActive()) trimCalibrationCancel();
  motorStopAll();
  calibrationChannel = static_cast<int>(motor);
  savedChannel = settings.channel[motor];
}
bool trimCalibrationActive() { return calibrationChannel >= 0; }
int trimCalibrationMotor() { return calibrationChannel; }

void trimCalibrationStep(int power) {
  if (!trimCalibrationActive()) return;
  const MotorChannel motor = static_cast<MotorChannel>(calibrationChannel);
  // Bounded single-channel pulse; bypass trim, retain limit/reverse/ramp.
  motorStopAll();
  const int bounded = clampValue(power, -calibrationMaxPower, calibrationMaxPower);
  if (bounded == 0) return;
  ess_detail::setMotorUntrimmed(motor, bounded);
  const uint32_t start = static_cast<uint32_t>(millis());
  while (static_cast<uint32_t>(millis()) - start < calibrationPulseMs) {
    motorUpdate();
    if (!motionEnabled()) break;
    delay(1);
  }
  motorStop(motor);
}
void trimCalibrationStop() {
  if (trimCalibrationActive())
    motorStop(static_cast<MotorChannel>(calibrationChannel));
}
void trimCalibrationAccept(int trim) {
  if (!trimCalibrationActive()) return;
  trimCalibrationStop();
  trimMotorSet(static_cast<MotorChannel>(calibrationChannel), trim);
  calibrationChannel = -1;
}
void trimCalibrationCancel() {
  if (!trimCalibrationActive()) return;
  trimCalibrationStop();
  settings.channel[calibrationChannel] = savedChannel;
  calibrationChannel = -1;
}

void trimProfileCapture(int slot) {
  if (!validSlot(slot) || trimCalibrationActive()) return;
  profiles[slot].settings = settings;
  profiles[slot].exists = true;
}
bool trimProfileApply(int slot) {
  if (!validSlot(slot) || !profiles[slot].exists || trimCalibrationActive()) return false;
  settings = profiles[slot].settings;
  return true;
}
void trimProfileClear(int slot) {
  if (validSlot(slot)) profiles[slot] = Profile{};
}
bool trimProfileExists(int slot) { return validSlot(slot) && profiles[slot].exists; }

void trimAdjustLeft(int delta) {
  settings.left = clampTrim(static_cast<int64_t>(settings.left) + delta);
}
void trimAdjustRight(int delta) {
  settings.right = clampTrim(static_cast<int64_t>(settings.right) + delta);
}
void trimAdjustMotor(MotorChannel motor, int delta) {
  if (valid(motor))
    settings.channel[motor].general =
      clampTrim(static_cast<int64_t>(settings.channel[motor].general) + delta);
}
