#include "ESS_Motion2350Pro.h"
#include <cassert>
#include <cstdio>
#include <vector>

namespace {
uint32_t clockMs = 0;
bool configured[8] = {};
bool servo[8] = {};
int level[8] = {};
struct Write { int pin; int value; uint32_t at; };
std::vector<Write> writes;
void advance(uint32_t ms) { clockMs += ms; }
}

unsigned long millis() { return clockMs; }
void delay(unsigned long ms) { advance(static_cast<uint32_t>(ms)); }
bool servoAttached(int pin) {
  assert(pin >= 0 && pin < 8);
  return servo[pin];
}
void pinMode(int pin, int mode) {
  assert(pin >= 0 && pin < 8 && mode == OUTPUT && !servo[pin]);
  configured[pin] = true;
}
void digitalWrite(int pin, int value) {
  assert(pin >= 0 && pin < 8 && !servo[pin]);
  level[pin] = value;
  writes.push_back({pin, value, clockMs});
}

int main() {
  // Reads, stop, and all-LED commands do not configure unused pins.
  assert(!ledState(0) && !ledBlinkActive(0));
  ledBlinkStop(0); ledOnAll(); ledOffAll();
  ledOn(-1); ledOff(8); ledToggle(20);
  ledBlinkStart(21, 10, 10); ledBlink(26, 10);
  ledPulse(27, 10); ledUpdate();
  assert(writes.empty());

  ledOn(0);
  assert(configured[0] && ledState(0) && level[0] == HIGH);
  ledToggle(0);
  assert(!ledState(0) && level[0] == LOW);
  ledWrite(1, true);
  ledOff(0); ledOnAll();
  assert(ledState(0) && ledState(1) && !configured[2]);
  ledOffAll();
  assert(!ledState(0) && !ledState(1));

  writes.clear();
  ledBlink(0, 10, 20, 2);
  assert(clockMs == 60 && !ledState(0));
  assert(writes.size() == 4);
  assert(writes[0].at == 0 && writes[0].value == HIGH);
  assert(writes[1].at == 10 && writes[1].value == LOW);
  assert(writes[2].at == 30 && writes[2].value == HIGH);
  assert(writes[3].at == 40 && writes[3].value == LOW);
  ledBlink(0, 5);
  assert(clockMs == 70 && !ledState(0));
  ledPulse(0, 15);
  assert(clockMs == 85 && !ledState(0));
  ledOn(0); ledPulse(0, 0);
  assert(clockMs == 85 && !ledState(0));
  ledBlink(0, 10, 20, -1);
  assert(clockMs == 85 && !ledState(0));
  ledBlink(0, 0, 20, 3);
  assert(clockMs == 85 && !ledState(0));

  ledBlinkStart(0, 10, 20);
  ledBlinkStart(1, 15, 25);
  assert(ledState(0) && ledState(1) && ledBlinkActive(0));
  advance(9); ledUpdate();
  assert(ledState(0) && ledState(1));
  advance(1); ledUpdate();
  assert(!ledState(0) && ledState(1));
  advance(5); ledUpdate();
  assert(!ledState(0) && !ledState(1));
  advance(15); ledUpdate();
  assert(ledState(0) && !ledState(1));
  ledOn(1);
  assert(!ledBlinkActive(1) && ledState(1));
  ledBlinkStop(0);
  assert(!ledBlinkActive(0) && !ledState(0));
  ledBlinkStart(0, 0, 10);
  assert(!ledBlinkActive(0) && !ledState(0));
  ledBlinkStart(0, 10, 0);
  assert(!ledBlinkActive(0) && !ledState(0));

  clockMs = UINT32_MAX - 5;
  ledBlinkStart(0, 10, 20);
  advance(9); ledUpdate();
  assert(ledState(0));
  advance(1); ledUpdate();
  assert(!ledState(0));
  // Late update switches once and restarts the interval.
  advance(100); ledUpdate();
  assert(ledState(0));
  ledUpdate();
  assert(ledState(0));
  ledOffAll();
  assert(!ledBlinkActive(0) && !ledState(1));

  servo[2] = true;
  const auto before = writes.size();
  ledOn(2); ledPulse(2, 10); ledBlinkStart(2, 10, 10);
  ledUpdate(); ledBlinkStop(2);
  assert(writes.size() == before && !configured[2] && !ledState(2));
  ledBlinkStart(3, 5, 5);
  servo[3] = true;
  advance(5); ledUpdate();
  assert(!ledBlinkActive(3));
  servo[3] = false;
  ledOn(3);
  assert(ledState(3) && configured[3]);

  std::puts("Digital output tests passed");
}
