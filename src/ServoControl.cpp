#include "ESS_Motion2350Pro.h"
#include "PinUseInternal.h"
#include <Servo.h>

namespace {
constexpr int pinCount = 8;
constexpr int defaultMinUs = 1000;
constexpr int defaultMaxUs = 2000;
constexpr int defaultNeutralUs = 1500;

struct ServoState {
  bool continuous = false;
  bool moving = false;
  bool reverse = false;
  int minAngle = 0;
  int maxAngle = 180;
  int home = 90;
  int offset = 0;
  int minUs = defaultMinUs;
  int maxUs = defaultMaxUs;
  int neutralUs = defaultNeutralUs;
  int angle = 90;
  int from = 90;
  int target = 90;
  uint32_t started = 0;
  uint32_t duration = 0;
};

Servo channels[pinCount];
ServoState state[pinCount];

bool validPin(int pin) { return pin >= 0 && pin < pinCount; }
uint32_t nowMs() { return static_cast<uint32_t>(millis()); }
int clampValue(int value, int lo, int hi) {
  return value < lo ? lo : value > hi ? hi : value;
}
bool positionMode(int pin) {
  return validPin(pin) && channels[pin].attached() && !state[pin].continuous;
}
bool continuousMode(int pin) {
  return validPin(pin) && channels[pin].attached() && state[pin].continuous;
}
int logicalAngle(const ServoState& s, int angle) {
  return clampValue(angle, s.minAngle, s.maxAngle);
}
int physicalAngle(const ServoState& s, int angle) {
  angle = logicalAngle(s, angle);
  if (s.reverse) angle = s.minAngle + s.maxAngle - angle;
  return clampValue(angle + s.offset, s.minAngle, s.maxAngle);
}
int angleToUs(const ServoState& s, int angle) {
  return s.minUs + ((s.maxUs - s.minUs) * angle + 90) / 180;
}
int usToLogical(const ServoState& s, int us) {
  const int span = s.maxUs - s.minUs;
  int angle = ((us - s.minUs) * 180 + span/2) / span;
  angle -= s.offset;
  if (s.reverse) angle = s.minAngle + s.maxAngle - angle;
  return logicalAngle(s, angle);
}
void writePosition(int pin, int angle) {
  ServoState& s = state[pin];
  s.angle = logicalAngle(s, angle);
  channels[pin].writeMicroseconds(angleToUs(s, physicalAngle(s, s.angle)));
}
bool validPulseRange(int lo, int hi) {
  return lo >= 500 && hi <= 2500 && lo < hi;
}
bool validNeutral(int us) { return us >= 1100 && us <= 1900; }

void updateOne(int pin, uint32_t now) {
  ServoState& s = state[pin];
  if (!s.moving) return;
  if (!positionMode(pin)) { s.moving = false; return; }
  const uint32_t elapsed = now - s.started;
  if (elapsed >= s.duration) {
    writePosition(pin, s.target);
    s.moving = false;
    return;
  }
  const int angle = s.from + static_cast<int>(
      static_cast<int64_t>(s.target - s.from) * elapsed / s.duration);
  if (angle != s.angle) writePosition(pin, angle);
}

void waitWithServoUpdates(uint32_t duration) {
  const uint32_t started = nowMs();
  while (nowMs() - started < duration) {
    servoUpdate();
    delay(1);
  }
  servoUpdate();
}
}

void servoAttach(int pin) {
  servoAttach(pin, defaultMinUs, defaultMaxUs);
}

namespace {
void attachPosition(int pin, int minUs, int maxUs, int initialAngle) {
  if (!validPin(pin) || channels[pin].attached() ||
      !validPulseRange(minUs, maxUs) ||
      !ess_detail::claimPin(pin, ess_detail::PinOwner::Servo)) return;
  ServoState& s = state[pin];
  s.minUs = minUs;
  s.maxUs = maxUs;
  s.continuous = false;
  s.moving = false;
  s.angle = logicalAngle(s, initialAngle);
  // Arduino-Pico supports an initial pulse in attach().
  const int initial = angleToUs(s, physicalAngle(s, s.angle));
  channels[pin].attach(pin, minUs, maxUs, initial);
  if (!channels[pin].attached()) {
    pinMode(pin, INPUT);
    ess_detail::releasePin(pin, ess_detail::PinOwner::Servo);
  }
}
} // namespace

void servoAttach(int pin, int initialAngle) {
  attachPosition(pin, defaultMinUs, defaultMaxUs, initialAngle);
}
void servoAttach(int pin, int minUs, int maxUs) {
  attachPosition(pin, minUs, maxUs, 90);
}

bool servoAttached(int pin) {
  return validPin(pin) && channels[pin].attached();
}

void servoDetach(int pin) {
  if (!servoAttached(pin)) return;
  if (continuousMode(pin)) {
    servo360Stop(pin);
    delay(20); // Allow a neutral refresh before releasing the pin.
  }
  channels[pin].detach();
  pinMode(pin, INPUT);
  ess_detail::releasePin(pin, ess_detail::PinOwner::Servo);
  state[pin].moving = false;
}
void servoDetachAll() {
  for (int pin=0; pin<pinCount; ++pin) servoDetach(pin);
}

void servoWrite(int pin, int angle) {
  if (!positionMode(pin)) return;
  state[pin].moving = false;
  writePosition(pin, angle);
}
int servoRead(int pin) {
  return positionMode(pin) ? state[pin].angle : 0;
}
void servoWriteUs(int pin, uint32_t us) {
  if (!positionMode(pin)) return;
  ServoState& s = state[pin];
  s.moving = false;
  const int lo = angleToUs(s, s.minAngle);
  const int hi = angleToUs(s, s.maxAngle);
  const int pulse = us < static_cast<uint32_t>(lo) ? lo :
                    us > static_cast<uint32_t>(hi) ? hi : static_cast<int>(us);
  channels[pin].writeMicroseconds(pulse);
  s.angle = usToLogical(s, pulse);
}
int servoReadUs(int pin) {
  return servoAttached(pin) ? channels[pin].readMicroseconds() : 0;
}
void servoSetRange(int pin, int minAngle, int maxAngle) {
  if (!validPin(pin) || continuousMode(pin) ||
      minAngle < 0 || maxAngle > 180 || minAngle > maxAngle) return;
  ServoState& s = state[pin];
  s.minAngle = minAngle;
  s.maxAngle = maxAngle;
  s.home = logicalAngle(s, s.home);
  s.moving = false;
}
int servoGetMinAngle(int pin) { return validPin(pin) ? state[pin].minAngle : 0; }
int servoGetMaxAngle(int pin) { return validPin(pin) ? state[pin].maxAngle : 0; }

void servoSetHome(int pin, int angle) {
  if (validPin(pin) && !continuousMode(pin))
    state[pin].home = logicalAngle(state[pin], angle);
}
int servoGetHome(int pin) { return validPin(pin) ? state[pin].home : 0; }
void servoHome(int pin) {
  if (positionMode(pin)) servoWrite(pin, state[pin].home);
}
void servoHomeAll() {
  for (int pin=0; pin<pinCount; ++pin) servoHome(pin);
}

void servoSetReverse(int pin, bool on) {
  if (!validPin(pin) || continuousMode(pin)) return;
  state[pin].reverse = on;
  state[pin].moving = false;
}
bool servoGetReverse(int pin) { return validPin(pin) && state[pin].reverse; }

void servoSetOffset(int pin, int delta) {
  if (!validPin(pin) || continuousMode(pin)) return;
  state[pin].offset = clampValue(delta, -180, 180);
  state[pin].moving = false;
}
int servoGetOffset(int pin) { return validPin(pin) ? state[pin].offset : 0; }

void servoStartMove(int pin, int angle, uint32_t ms) {
  if (!positionMode(pin)) return;
  ServoState& s = state[pin];
  const int target = logicalAngle(s, angle);
  if (ms == 0 || target == s.angle) {
    servoWrite(pin, target);
    return;
  }
  // Configuration may have changed; the next move starts at the last
  // commanded logical angle, constrained to the current range.
  s.from = logicalAngle(s, s.angle);
  s.target = target;
  s.started = nowMs();
  s.duration = ms;
  s.moving = true;
}
void servoUpdate() {
  const uint32_t now = nowMs();
  for (int pin=0; pin<pinCount; ++pin) updateOne(pin, now);
}
bool servoMoving(int pin) { return positionMode(pin) && state[pin].moving; }

void servoMove_time(int pin, int angle, int time_ms) {
  if (!positionMode(pin)) return;
  if (time_ms <= 0) { servoWrite(pin, angle); return; }
  servoStartMove(pin, angle, static_cast<uint32_t>(time_ms));
  waitWithServoUpdates(static_cast<uint32_t>(time_ms));
}

void servoSweep(int pin, int fromAngle, int toAngle, uint32_t stepMs) {
  if (!positionMode(pin)) return;
  const ServoState& s = state[pin];
  int angle = logicalAngle(s, fromAngle);
  const int end = logicalAngle(s, toAngle);
  const int step = angle < end ? 1 : -1;
  servoWrite(pin, angle);
  if (stepMs == 0) { if (angle != end) servoWrite(pin,end); return; }
  while (angle != end) {
    waitWithServoUpdates(stepMs);
    angle += step;
    servoWrite(pin, angle);
  }
}

void servoHold(int pin) {
  if (positionMode(pin)) state[pin].moving = false;
  else if (continuousMode(pin)) servo360Stop(pin);
}
void servoHoldAll() {
  for (int pin=0; pin<pinCount; ++pin) servoHold(pin);
}

void servo360Attach(int pin, int neutralUs) {
  if (!validPin(pin) || channels[pin].attached() || !validNeutral(neutralUs) ||
      !ess_detail::claimPin(pin, ess_detail::PinOwner::Servo)) return;
  ServoState& s = state[pin];
  s.continuous = true;
  s.moving = false;
  s.minUs = defaultMinUs;
  s.maxUs = defaultMaxUs;
  s.neutralUs = neutralUs;
  channels[pin].attach(pin, s.minUs, s.maxUs, neutralUs);
  if (!channels[pin].attached()) {
    pinMode(pin, INPUT);
    ess_detail::releasePin(pin, ess_detail::PinOwner::Servo);
  }
}
void servo360Write(int pin, int power) {
  if (!continuousMode(pin)) return;
  const ServoState& s = state[pin];
  const int p = clampValue(power, -255, 255);
  const int pulse = p >= 0
    ? s.neutralUs + ((s.maxUs - s.neutralUs) * p + 127) / 255
    : s.neutralUs - ((s.neutralUs - s.minUs) * (-p) + 127) / 255;
  channels[pin].writeMicroseconds(pulse);
}
void servo360Stop(int pin) { servo360Write(pin, 0); }
void servo360Write_time(int pin, int power, int time_ms) {
  if (!continuousMode(pin)) return;
  if (time_ms > 0 && power != 0) {
    servo360Write(pin, power);
    waitWithServoUpdates(static_cast<uint32_t>(time_ms));
  }
  servo360Stop(pin);
}
void servo360SetNeutral(int pin, int neutralUs) {
  if (!validPin(pin) || !validNeutral(neutralUs)) return;
  state[pin].neutralUs = neutralUs;
  if (continuousMode(pin)) servo360Stop(pin);
}
int servo360GetNeutral(int pin) { return validPin(pin) ? state[pin].neutralUs : 0; }
