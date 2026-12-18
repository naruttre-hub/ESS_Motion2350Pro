#include "ESS_Motion2350Pro.h"

namespace {
constexpr int timerCount = 8;
struct TimerState {
  uint32_t startedAt;
  bool started;
};
TimerState timers[timerCount] = {};

bool validSlot(int slot) {
  return slot >= 0 && slot < timerCount;
}
}

void wait(uint32_t ms) {
  delay(ms);
}

void wait_us(uint32_t us) {
  delayMicroseconds(us);
}

void timerStart(int slot) {
  if (!validSlot(slot)) return;
  timers[slot].startedAt = static_cast<uint32_t>(millis());
  timers[slot].started = true;
}

uint32_t timerRead(int slot) {
  if (!validSlot(slot) || !timers[slot].started) return 0;
  // Unsigned subtraction handles a single millis() rollover.
  return static_cast<uint32_t>(millis()) - timers[slot].startedAt;
}

void timerReset(int slot) {
  timerStart(slot);
}

bool timerElapsed(int slot, uint32_t ms) {
  if (!validSlot(slot) || !timers[slot].started) return false;
  return timerRead(slot) >= ms;
}
