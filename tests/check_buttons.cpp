#include "ESS_Motion2350Pro.h"
#include <cassert>
#include <cstdio>
#include <vector>

namespace {
uint32_t clockMs = 0;
int levels[] = {HIGH, HIGH};
struct Event { uint32_t at; int pin; int level; };
std::vector<Event> events;

void reset(uint32_t start = 0) {
  clockMs = start;
  levels[0] = levels[1] = HIGH;
  events.clear();
  setSWDebounce(20);
}
void tick(uint32_t ms) { delay(ms); }
}

unsigned long millis() { return clockMs; }
// Isolated button test; real safety backend is tested separately.
void safetyPoll() {}
int digitalRead(int pin) {
  assert(pin == 20 || pin == 21);
  return levels[pin - 20];
}
void delay(unsigned long ms) {
  while (ms--) {
    ++clockMs;
    for (const auto& e : events) {
      if (e.at == clockMs) levels[e.pin - 20] = e.level;
    }
  }
}

int main() {
  reset();
  assert(readSW(20) == HIGH && readSW(-1) == HIGH);
  assert(!isSWPressed(20) && !isSWReleased(20));
  tick(20);
  assert(isSWReleased(20));
  assert(!isSWClicked(20));
  levels[0] = LOW;
  assert(!isSWPressed(20));
  tick(5);
  levels[0] = HIGH;
  assert(!isSWPressed(20));
  tick(5);
  levels[0] = LOW;
  assert(!isSWPressed(20));
  tick(20);
  assert(isSWPressed(20));
  assert(!isSWLongPressed(20, 100));
  tick(100);
  assert(isSWLongPressed(20, 100));
  assert(!isSWPressed(21));
  levels[0] = HIGH;
  assert(!isSWClicked(20));
  tick(20);
  assert(isSWClicked(20));
  assert(!isSWClicked(20));
  assert(isSWReleased(20));
  assert(!isSWLongPressed(20, 0));

  reset();
  assert(!isSWPressed(19) && !isSWReleased(22));
  assert(!isSWClicked(0) && !isSWLongPressed(-1, 0));
  waitSW(19); waitSWPress(19); waitSWRelease(19);
  assert(!waitSWTimeout(19, 100) && !waitSWTimeout(20, 0));
  assert(clockMs == 0);
  assert(!waitSWTimeout(20, 50) && clockMs == 50);

  reset();
  events = {{10,20,LOW},{50,20,HIGH}};
  assert(waitSWTimeout(20, 100) && clockMs == 70);

  reset();
  events = {{10,20,LOW}};
  assert(!waitSWTimeout(20, 50) && clockMs == 50);

  reset();
  events = {{10,21,LOW},{50,21,HIGH}};
  assert(waitAnySW() == 21 && clockMs == 70);

  reset();
  events = {{10,20,LOW},{10,21,LOW},{50,20,HIGH},{50,21,HIGH}};
  assert(waitAnySW() == 20 && clockMs == 70);

  reset();
  events = {{10,20,LOW},{50,20,HIGH}};
  waitSW_20();
  assert(clockMs == 70);

  reset(UINT32_MAX - 10);
  events = {{UINT32_MAX-5,21,LOW},{30,21,HIGH}};
  waitSW_21();
  assert(clockMs == 50);

  reset();
  setSWDebounce(0);
  assert(isSWReleased(20));
  levels[0] = LOW;
  assert(isSWPressed(20));
  levels[0] = HIGH;
  assert(isSWClicked(20));
  std::puts("Button tests passed");
}
