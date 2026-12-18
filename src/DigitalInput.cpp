#include "ESS_Motion2350Pro.h"
#include "PinUseInternal.h"

namespace {
constexpr int inputPins = 8;
struct InputState {
  bool configured = false;
  bool activeLow = false;
  bool counterEnabled = false;
  bool latch = false;
  bool rose = false;
  bool fell = false;
  int stable = LOW;
  int candidate = LOW;
  int edge = RISING;
  uint32_t debounce = 20;
  uint32_t candidateSince = 0;
  uint32_t stableSince = 0;
  uint32_t logicalSince = 0;
  uint32_t count = 0;
};
InputState states[inputPins];

bool validPin(int pin) { return pin >= 0 && pin < inputPins; }
uint32_t nowMs() { return static_cast<uint32_t>(millis()); }
bool active(const InputState& s) {
  return s.stable == (s.activeLow ? LOW : HIGH);
}
InputState* configured(int pin) {
  return validPin(pin) && ess_detail::inputReserved(pin) && states[pin].configured ? &states[pin] : nullptr;
}

void sample(int pin, uint32_t now) {
  InputState* s = configured(pin);
  if (!s) return;
  s->rose = s->fell = false;
  const int raw = digitalRead(pin) == HIGH ? HIGH : LOW;
  if (raw != s->candidate) {
    s->candidate = raw;
    s->candidateSince = now;
  }
  if (s->candidate != s->stable && now - s->candidateSince >= s->debounce) {
    s->stable = s->candidate;
    s->stableSince = s->logicalSince = now;
    s->rose = s->stable == HIGH;
    s->fell = s->stable == LOW;
    if (s->counterEnabled &&
        (s->edge == CHANGE || (s->edge == RISING && s->rose) ||
         (s->edge == FALLING && s->fell))) {
      if (s->count != UINT32_MAX) ++s->count;
    }
  }
  if (active(*s)) s->latch = true;
}

bool waitState(int pin, bool desired, uint32_t ms, bool timed) {
  if (!configured(pin)) return false;
  const uint32_t started = nowMs();
  for (;;) {
    inputUpdate(pin);
    if (!configured(pin)) return false;
    if (inputActive(pin) == desired) return true;
    if (timed && nowMs() - started >= ms) return false;
    delay(1);
  }
}
}

void inputBegin(int pin, bool pullup) {
  if (!validPin(pin) || servoAttached(pin) || !ess_detail::claimPin(pin, ess_detail::PinOwner::Input)) return;
  pinMode(pin, pullup ? INPUT_PULLUP : INPUT);
  InputState& s = states[pin];
  s = InputState{};
  s.configured = true;
  s.activeLow = pullup;
  s.stable = s.candidate = digitalRead(pin) == HIGH ? HIGH : LOW;
  s.candidateSince = s.stableSince = s.logicalSince = nowMs();
  s.latch = active(s);
}
int inputRead(int pin) {
  return configured(pin) ? (digitalRead(pin) == HIGH ? HIGH : LOW) : LOW;
}
bool inputActive(int pin) {
  InputState* s = configured(pin);
  return s && active(*s);
}
void inputSetActiveLow(int pin, bool on) {
  InputState* s = configured(pin);
  if (!s || s->activeLow == on) return;
  s->activeLow = on;
  s->logicalSince = nowMs();
  if (active(*s)) s->latch = true;
}
bool inputActiveLow(int pin) {
  InputState* s = configured(pin);
  return s && s->activeLow;
}
void inputSetDebounce(int pin, uint32_t ms) {
  InputState* s = configured(pin);
  if (!s) return;
  s->debounce = ms;
  s->candidate = inputRead(pin);
  s->candidateSince = nowMs();
}
uint32_t inputGetDebounce(int pin) {
  InputState* s = configured(pin);
  return s ? s->debounce : 0;
}
void inputUpdate(int pin) { sample(pin, nowMs()); }
void inputUpdateAll() {
  const uint32_t now = nowMs();
  for (int pin = 0; pin < inputPins; ++pin) sample(pin, now);
}
bool inputRose(int pin) {
  InputState* s = configured(pin);
  return s && s->rose;
}
bool inputFell(int pin) {
  InputState* s = configured(pin);
  return s && s->fell;
}
bool inputChanged(int pin) { return inputRose(pin) || inputFell(pin); }
uint32_t inputStableMs(int pin) {
  InputState* s = configured(pin);
  return s ? nowMs() - s->stableSince : 0;
}
uint32_t inputActiveMs(int pin) {
  InputState* s = configured(pin);
  return s && active(*s) ? nowMs() - s->logicalSince : 0;
}
uint32_t inputInactiveMs(int pin) {
  InputState* s = configured(pin);
  return s && !active(*s) ? nowMs() - s->logicalSince : 0;
}

uint32_t inputCounter(int pin) {
  InputState* s = configured(pin);
  return s ? s->count : 0;
}
void inputCounterReset(int pin) { inputCounterSet(pin, 0); }
void inputCounterSet(int pin, int value) {
  InputState* s = configured(pin);
  if (s) s->count = value < 0 ? 0u : static_cast<uint32_t>(value);
}
void inputCountEdge(int pin, int edge) {
  InputState* s = configured(pin);
  if (s && (edge == RISING || edge == FALLING || edge == CHANGE)) s->edge = edge;
}
void inputEnableCounter(int pin, bool on) {
  InputState* s = configured(pin);
  if (s) s->counterEnabled = on;
}
bool inputCounterEnabled(int pin) {
  InputState* s = configured(pin);
  return s && s->counterEnabled;
}

void inputWaitActive(int pin) { (void)waitState(pin, true, 0, false); }
void inputWaitInactive(int pin) { (void)waitState(pin, false, 0, false); }
bool inputWaitActive(int pin, uint32_t ms) { return waitState(pin, true, ms, true); }
bool inputWaitInactive(int pin, uint32_t ms) { return waitState(pin, false, ms, true); }
bool inputWaitChange(int pin, uint32_t ms) {
  if (!configured(pin)) return false;
  const uint32_t started = nowMs();
  inputUpdate(pin);
  // Discard the previous update's flag. A new confirmation from this
  // first sample is already a newly observed edge.
  if (inputChanged(pin)) return true;
  while (nowMs() - started < ms) {
    delay(1);
    inputUpdate(pin);
    if (inputChanged(pin)) return true;
  }
  return false;
}

bool inputLatch(int pin) {
  InputState* s = configured(pin);
  return s && s->latch;
}
void inputLatchClear(int pin) {
  InputState* s = configured(pin);
  if (s) s->latch = false;
}
void inputDetach(int pin) {
  if (!configured(pin)) return;
  pinMode(pin, INPUT);
  states[pin] = InputState{};
  ess_detail::releasePin(pin, ess_detail::PinOwner::Input);
}
bool inputConfigured(int pin) { return configured(pin) != nullptr; }
