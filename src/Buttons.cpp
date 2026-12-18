#include "ESS_Motion2350Pro.h"
#include "PinUseInternal.h"

namespace {
uint32_t debounceMs = 20;

struct ButtonState {
  bool sampled;
  int raw;
  uint32_t rawSince;
  bool stableKnown;
  int stable;
  uint32_t pressedAt;
  bool armed;
  bool clicked;
};

ButtonState buttons[2] = {};
uint32_t ownershipEpoch=0;

int indexFor(int pin) {
  if(ess_detail::emergencyPin()==pin) return -1;
  return pin == 20 ? 0 : pin == 21 ? 1 : -1;
}

uint32_t nowMs() {
  return static_cast<uint32_t>(millis());
}

// Poll frequently from loop() to observe every press/release.
void sample(ButtonState& state, int pin) {
  const uint32_t now = nowMs();
  const int raw = digitalRead(pin);
  if (!state.sampled || raw != state.raw) {
    state.sampled = true;
    state.raw = raw;
    state.rawSince = now;
  }
  if (now - state.rawSince < debounceMs) return;
  if (state.stableKnown && state.stable == raw) return;

  state.stableKnown = true;
  state.stable = raw;
  if (raw == LOW) {
    state.pressedAt = now;
    state.armed = true;
  } else if (state.armed) {
    state.clicked = true;
    state.armed = false;
  }
}

ButtonState* poll(int pin) {
  if(ownershipEpoch!=ess_detail::buttonOwnershipEpoch()) {
    for(auto& state:buttons) state=ButtonState{};
    ownershipEpoch=ess_detail::buttonOwnershipEpoch();
  }
  const int i = indexFor(pin);
  if (i < 0) return nullptr;
  sample(buttons[i], pin);
  return &buttons[i];
}

bool stableAt(const ButtonState& state, int level) {
  return state.stableKnown && state.stable == level;
}

// Fresh state per blocking wait; no stale debounced input.
bool waitLevel(int pin, int level, bool limited,
               uint32_t started, uint32_t timeout) {
  ButtonState state = {};
  while (true) {
    if (limited && nowMs() - started >= timeout) return false;
    sample(state, pin);
    if (stableAt(state, level)) return true;
    safetyPoll();
    delay(1);
  }
}
}

int readSW(int pin) {
  return indexFor(pin) < 0 ? HIGH : digitalRead(pin);
}

bool isSWPressed(int pin) {
  ButtonState* state = poll(pin);
  return state && stableAt(*state, LOW);
}

bool isSWReleased(int pin) {
  ButtonState* state = poll(pin);
  return state && stableAt(*state, HIGH);
}

void waitSWPress(int pin) {
  if (indexFor(pin) >= 0) waitLevel(pin, LOW, false, 0, 0);
}

void waitSWRelease(int pin) {
  if (indexFor(pin) >= 0) waitLevel(pin, HIGH, false, 0, 0);
}

void waitSW(int pin) {
  if (indexFor(pin) < 0) return;
  waitSWPress(pin);
  waitSWRelease(pin);
}

void waitSW_20() { waitSW(20); }
void waitSW_21() { waitSW(21); }

int waitAnySW() {
  ButtonState states[2] = {};
  while (true) {
    for (int i = 0; i < 2; ++i) {
      const int pin = 20 + i;
      if(indexFor(pin)<0) continue;
      sample(states[i], pin);
      if (stableAt(states[i], LOW)) {
        waitSWRelease(pin);
        return pin;
      }
    }
    safetyPoll();
    delay(1);
  }
}

bool waitSWTimeout(int pin, uint32_t ms) {
  if (indexFor(pin) < 0 || ms == 0) return false;
  const uint32_t started = nowMs();
  return waitLevel(pin, LOW, true, started, ms)
      && waitLevel(pin, HIGH, true, started, ms);
}

void setSWDebounce(uint32_t ms) {
  debounceMs = ms;
  for (auto& state : buttons) state = ButtonState{};
}

bool isSWClicked(int pin) {
  ButtonState* state = poll(pin);
  if (!state || !state->clicked) return false;
  state->clicked = false;
  return true;
}

bool isSWLongPressed(int pin, uint32_t ms) {
  ButtonState* state = poll(pin);
  return state && stableAt(*state, LOW)
      && state->raw == LOW && nowMs() - state->pressedAt >= ms;
}
