#include "ESS_Motion2350Pro.h"
#include "PinUseInternal.h"

namespace {
constexpr int ledPinCount = 8;

struct LedState {
  bool registered;
  bool on;
  bool blinking;
  uint32_t onMs;
  uint32_t offMs;
  uint32_t changedAt;
};

LedState leds[ledPinCount] = {};

uint32_t nowMs() {
  return static_cast<uint32_t>(millis());
}

bool validPin(int pin) {
  return pin >= 0 && pin < ledPinCount;
}

void relinquishLed(int pin) {
  // Called synchronously before a new owner configures this GPIO.
  digitalWrite(pin, LOW);
  leds[pin] = LedState{};
}

LedState* usable(int pin) {
  if (!validPin(pin)) return nullptr;
  if (servoAttached(pin) || !ess_detail::canClaimPin(pin, ess_detail::PinOwner::Led)) {
    // Defensive handling for isolated legacy tests and stale state.
    ess_detail::releasePin(pin, ess_detail::PinOwner::Led);
    leds[pin] = LedState{};
    return nullptr;
  }
  return &leds[pin];
}

void apply(int pin, LedState& led, bool on) {
  digitalWrite(pin, on ? HIGH : LOW);
  led.on = on;
}

LedState* prepare(int pin) {
  LedState* led = usable(pin);
  if (!led || !ess_detail::claimPin(pin, ess_detail::PinOwner::Led, relinquishLed)) return nullptr;
  if (!led->registered) {
    digitalWrite(pin, LOW);
    pinMode(pin, OUTPUT);
    apply(pin, *led, false);
    led->registered = true;
  }
  return led;
}

void writeManual(int pin, LedState& led, bool on) {
  led.blinking = false;
  apply(pin, led, on);
}
}

void ledWrite(int pin, bool on) {
  LedState* led = prepare(pin);
  if (led) writeManual(pin, *led, on);
}

void ledOn(int pin) { ledWrite(pin, true); }
void ledOff(int pin) { ledWrite(pin, false); }

void ledToggle(int pin) {
  LedState* led = prepare(pin);
  if (led) writeManual(pin, *led, !led->on);
}

bool ledState(int pin) {
  LedState* led = usable(pin);
  return led && led->registered && led->on;
}

void ledBlink(int pin, uint32_t ms) {
  ledBlink(pin, ms, ms, 1);
}

void ledBlink(int pin, uint32_t onMs, uint32_t offMs, int count) {
  LedState* led = prepare(pin);
  if (!led) return;
  led->blinking = false;
  if (count <= 0 || onMs == 0) {
    apply(pin, *led, false);
    return;
  }
  for (int i = 0; i < count; ++i) {
    apply(pin, *led, true);
    delay(onMs);
    apply(pin, *led, false);
    if (offMs > 0) delay(offMs);
  }
}

void ledPulse(int pin, uint32_t ms) {
  LedState* led = prepare(pin);
  if (!led) return;
  led->blinking = false;
  if (ms > 0) {
    apply(pin, *led, true);
    delay(ms);
  }
  apply(pin, *led, false);
}

void ledBlinkStart(int pin, uint32_t onMs, uint32_t offMs) {
  LedState* led = prepare(pin);
  if (!led) return;
  if (onMs == 0 || offMs == 0) {
    writeManual(pin, *led, false);
    return;
  }
  led->onMs = onMs;
  led->offMs = offMs;
  led->blinking = true;
  apply(pin, *led, true);
  led->changedAt = nowMs();
}

void ledBlinkStop(int pin) {
  LedState* led = usable(pin);
  if (led && led->registered) writeManual(pin, *led, false);
}

bool ledBlinkActive(int pin) {
  LedState* led = usable(pin);
  return led && led->registered && led->blinking;
}

void ledUpdate() {
  for (int pin = 0; pin < ledPinCount; ++pin) {
    LedState* led = usable(pin);
    if (!led || !led->registered || !led->blinking) continue;
    const uint32_t now = nowMs();
    const uint32_t interval = led->on ? led->onMs : led->offMs;
    // Unsigned subtraction handles a millis() rollover.
    if (now - led->changedAt >= interval) {
      apply(pin, *led, !led->on);
      led->changedAt = now;
    }
  }
}

void ledOnAll() {
  for (int pin = 0; pin < ledPinCount; ++pin) {
    LedState* led = usable(pin);
    if (led && led->registered) writeManual(pin, *led, true);
  }
}

void ledOffAll() {
  for (int pin = 0; pin < ledPinCount; ++pin) {
    LedState* led = usable(pin);
    if (led && led->registered) writeManual(pin, *led, false);
  }
}
