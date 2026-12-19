#include "ESS_Motion2350Pro.h"
#include "MotorInternal.h"
#include "SafetyInternal.h"
#include <CytronMotorDriver.h>

#if defined(ARDUINO_CYTRON_MOTION_2350_PRO)
#include <hardware/gpio.h>
#define ESS_ACTIVE_BRAKE_BOARD 1
#else
#define ESS_ACTIVE_BRAKE_BOARD 0
#endif

namespace {
struct MotorState {
  bool reverse = false;
  bool braking = false;
  int limit = 255;
  uint32_t rampMs = 0;
  int target = 0;
  int output = 0;
  int from = 0;
  uint32_t started = 0;
};

MotorState motors[4];

struct DriveConstraint {
  int limit = 255;
  uint32_t rampMs = 0;
};
DriveConstraint driveConstraints[4];

int effectiveLimit(MotorChannel motor) {
  const int individual = motors[motor].limit;
  const int group = driveConstraints[motor].limit;
  return individual < group ? individual : group;
}

uint32_t effectiveRamp(MotorChannel motor) {
  const uint32_t individual = motors[motor].rampMs;
  const uint32_t group = driveConstraints[motor].rampMs;
  return individual > group ? individual : group;
}

bool valid(MotorChannel motor) { return motor <= M4; }
uint32_t nowMs() { return static_cast<uint32_t>(millis()); }

int clampInt(int value, int low, int high) {
  return value < low ? low : value > high ? high : value;
}

CytronMD& driver(MotorChannel motor) {
  // Preserve the existing PWM_PWM configuration.
  static CytronMD drivers[] = {
    {PWM_PWM, PIN_M1A, PIN_M1B}, {PWM_PWM, PIN_M2A, PIN_M2B},
    {PWM_PWM, PIN_M3A, PIN_M3B}, {PWM_PWM, PIN_M4A, PIN_M4B}
  };
  return drivers[motor];
}

#if ESS_ACTIVE_BRAKE_BOARD
constexpr uint8_t brakePins[][2] = {
  {PIN_M1A, PIN_M1B}, {PIN_M2A, PIN_M2B},
  {PIN_M3A, PIN_M3B}, {PIN_M4A, PIN_M4B}
};
uint32_t brakeMask(MotorChannel motor) {
  return (uint32_t(1) << brakePins[motor][0]) |
         (uint32_t(1) << brakePins[motor][1]);
}
void engageBrake(MotorChannel motor) {
  driver(motor).setSpeed(0);
  const uint32_t mask = brakeMask(motor);
  gpio_clr_mask(mask);
  gpio_set_dir_out_masked(mask);
  gpio_set_function(brakePins[motor][0], GPIO_FUNC_SIO);
  gpio_set_function(brakePins[motor][1], GPIO_FUNC_SIO);
  gpio_set_mask(mask);
}
#endif

void apply(MotorChannel motor, int output) {
  MotorState& s = motors[motor];
#if ESS_ACTIVE_BRAKE_BOARD
  if (s.braking) {
    gpio_clr_mask(brakeMask(motor));
    s.braking = false;
  }
#endif
  // Send a zero command before a sign reversal. This is not a timed dead band.
  if ((s.output > 0 && output < 0) || (s.output < 0 && output > 0))
    driver(motor).setSpeed(0);
  driver(motor).setSpeed(output);
  s.output = output;
}

void updateOne(MotorChannel motor, uint32_t now) {
  MotorState& s = motors[motor];
  if (s.target == s.output) return;
  const uint32_t elapsed = now - s.started;
  const uint32_t ramp = effectiveRamp(motor);
  if (ramp == 0 || elapsed >= ramp) {
    apply(motor, s.target);
    return;
  }
  const int next = s.from + static_cast<int>(
    static_cast<int64_t>(s.target - s.from) * elapsed / ramp);
  if (next != s.output) apply(motor, next);
}

void retarget(MotorChannel motor, int target, uint32_t now) {
  MotorState& s = motors[motor];
  s.target = target;
  s.from = s.output;
  s.started = now;
  // Zero is always immediate; a nonzero target uses configured ramp time.
  if (target == 0 || effectiveRamp(motor) == 0) apply(motor, target);
}

void applyConstraints(MotorChannel motor, uint32_t previousRamp) {
  MotorState& s = motors[motor];
  const int limit = effectiveLimit(motor);
  const int target = clampInt(s.target, -limit, limit);
  const int output = clampInt(s.output, -limit, limit);
  const bool clipped = output != s.output;
  if (clipped) apply(motor, output);
  if (target != s.target || clipped ||
      (s.target != s.output && previousRamp != effectiveRamp(motor))) {
    retarget(motor, target, nowMs());
  }
}

void waitWithRamp(uint32_t duration) {
  bool ramping = false;
  for (int i = 0; i < 4; ++i)
    if (motorIsRamping(static_cast<MotorChannel>(i))) ramping = true;
  if (!ramping && !ess_detail::safetyMonitoring()) {
    delay(duration);
    return;
  }
  const uint32_t started = nowMs();
  while (nowMs() - started < duration) {
    motorUpdate();
    if (!motionEnabled()) break;
    delay(1);
  }
}
}

void ess_detail::configureDriveMotor(MotorChannel motor, int limit, uint32_t rampMs) {
  if (!valid(motor)) return;
  const uint32_t previousRamp = effectiveRamp(motor);
  driveConstraints[motor].limit = clampInt(limit, 0, 255);
  driveConstraints[motor].rampMs = rampMs;
  applyConstraints(motor, previousRamp);
}

void ess_detail::setMotorUntrimmed(MotorChannel motor, int power) {
  if (!valid(motor)) return;
  MotorState& s = motors[motor];
  const int limit = effectiveLimit(motor);
  const int bounded = clampInt(power, -limit, limit);
  if (bounded != 0 && !ess_detail::safetyPermitMotor()) return;
  if (bounded != 0) ess_detail::safetyNoteMotorCommand();
  const int target = s.reverse ? -bounded : bounded;
  // Repeated commands do not restart an active ramp.
  if (target == 0) {
#if ESS_ACTIVE_BRAKE_BOARD
    if (s.braking && !motionEnabled() && safetyGetMotorMode() == 1) return;
#endif
    retarget(motor, 0, nowMs());
    return;
  }
  const uint32_t now = nowMs();
  // A new command must take precedence over a stale pending ramp.
  // Do not advance the old target before applying the new command.
  if (target != s.target) retarget(motor, target, now);
}

void setMotor(MotorChannel motor, int power) {
  ess_detail::setMotorUntrimmed(motor, trimMotorPreview(motor, power));
}

void setMotors(int p1, int p2, int p3, int p4) {
  setMotor(M1, p1); setMotor(M2, p2); setMotor(M3, p3); setMotor(M4, p4);
}

void motorStop(MotorChannel motor) { setMotor(motor, 0); }
void motorStopAll() { setMotors(0, 0, 0, 0); }

// Development candidate: official Cytron CircuitPython example distinguishes
// both-high brake from both-low coast. Physical validation is still required.
void motorBrake(MotorChannel motor) {
  if (!valid(motor)) return;
#if ESS_ACTIVE_BRAKE_BOARD
  MotorState& s = motors[motor];
  s.target = s.output = s.from = 0;
  s.started = nowMs();
  if (!s.braking) {
    engageBrake(motor);
    s.braking = true;
  }
#else
  motorStop(motor);
#endif
}
void motorBrakeAll() {
  for (int i = 0; i < 4; ++i) motorBrake(static_cast<MotorChannel>(i));
}

void motorSetReverse(MotorChannel motor, bool on) {
  if (!valid(motor)) return;
  MotorState& s = motors[motor];
  if (s.reverse != on) {
    motorStop(motor);
    s.reverse = on;
  }
}

bool motorGetReverse(MotorChannel motor) {
  return valid(motor) && motors[motor].reverse;
}

void motorSetLimit(MotorChannel motor, int limit) {
  if (!valid(motor)) return;
  MotorState& s = motors[motor];
  s.limit = clampInt(limit, 0, 255);
  applyConstraints(motor, effectiveRamp(motor));
}

int motorGetLimit(MotorChannel motor) {
  return valid(motor) ? motors[motor].limit : 0;
}

void motorSetRamp(MotorChannel motor, uint32_t ms) {
  if (!valid(motor)) return;
  MotorState& s = motors[motor];
  if (s.rampMs == ms) return;
  const uint32_t previousRamp = effectiveRamp(motor);
  s.rampMs = ms;
  applyConstraints(motor, previousRamp);
}

uint32_t motorGetRamp(MotorChannel motor) {
  return valid(motor) ? motors[motor].rampMs : 0;
}

int motorTarget(MotorChannel motor) {
  return valid(motor) ? motors[motor].target : 0;
}

int motorOutput(MotorChannel motor) {
  return valid(motor) ? motors[motor].output : 0;
}

void motorForward(MotorChannel motor, int speed) {
  setMotor(motor, clampInt(speed, 0, 255));
}

void motorBackward(MotorChannel motor, int speed) {
  setMotor(motor, -clampInt(speed, 0, 255));
}

bool motorIsRunning(MotorChannel motor) { return motorOutput(motor) != 0; }

bool motorIsRamping(MotorChannel motor) {
  return valid(motor) && motors[motor].target != motors[motor].output;
}

void motorUpdate() {
  ess_detail::safetyService();
  if (!motionEnabled()) return;
  const uint32_t now = nowMs();
  for (int i = 0; i < 4; ++i) updateOne(static_cast<MotorChannel>(i), now);
}

void motorRun_time(MotorChannel motor, int power, int time_ms) {
  if (!valid(motor)) return;
  if (time_ms > 0 && power != 0) {
    setMotor(motor, power);
    waitWithRamp(static_cast<uint32_t>(time_ms));
  }
  motorStop(motor);
}

void motorResetConfig(MotorChannel motor) {
  if (!valid(motor)) return;
  motorStop(motor);
  const bool heldBrake = motors[motor].braking;
  motors[motor] = MotorState{};
  motors[motor].braking = heldBrake;
}

void motorResetAllConfig() {
  for (int i = 0; i < 4; ++i) motorResetConfig(static_cast<MotorChannel>(i));
}
