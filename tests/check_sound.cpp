#include "ESS_Motion2350Pro.h"
#include <cassert>
#include <cstdio>
#include <vector>

struct Event { uint32_t hz; uint64_t at; };
std::vector<Event> events;
uint64_t waited = 0;
unsigned int currentHz = 0;

void delay(unsigned long ms) { waited += ms; }

void tone(uint8_t pin, unsigned int hz, unsigned long duration) {
  assert(pin == 22 && hz >= 31 && hz <= 10000 && duration == 0);
  currentHz = hz;
  events.push_back({hz, waited});
}

void noTone(uint8_t pin) {
  assert(pin == 22);
  currentHz = 0;
  events.push_back({0, waited});
}

int main() {
  assert(buzzerFrequency() == 1000 && !buzzerIsActive());
  buzzerOff();
  assert(events.empty());
  beep();
  assert(waited == 100 && currentHz == 0 && !buzzerIsActive());
  assert(events.size() == 2 && events[0].hz == 1000 && events[1].at == 100);

  buzzerSetFrequency(440);
  assert(buzzerFrequency() == 440 && !buzzerIsActive());
  buzzerOn();
  assert(currentHz == 440 && buzzerIsActive());
  buzzerSetFrequency(880);
  assert(currentHz == 880 && buzzerIsActive());
  buzzerTone(1);
  assert(currentHz == 31 && buzzerFrequency() == 31);
  buzzerTone(UINT32_MAX);
  assert(currentHz == 10000);
  buzzerSetFrequency(0);
  assert(currentHz == 0 && !buzzerIsActive());
  buzzerOn();
  assert(!buzzerIsActive());
  buzzerTone(700);
  assert(currentHz == 700 && buzzerIsActive());
  buzzerOff();
  assert(buzzerFrequency() == 700 && !buzzerIsActive());

  buzzerTone(523, 25);
  assert(waited == 125 && currentHz == 0 && !buzzerIsActive());
  beep(0, 20);
  assert(waited == 145 && !buzzerIsActive());
  buzzerTone(800);
  buzzerTone(1000, 0);
  assert(waited == 145 && !buzzerIsActive());
  buzzerTone(600);
  soundRest(30);
  assert(waited == 175 && currentHz == 0);
  soundNote(440, 10);
  assert(waited == 185 && !buzzerIsActive());

  events.clear();
  soundRepeat(500, 10, 20, 3);
  assert(waited == 275 && currentHz == 0);
  assert(events.size() == 6 && events[0].at == 185 && events[5].at == 255);
  soundRepeat(500, 10, 20, 0);
  soundRepeat(500, 0, 20, 3);
  assert(waited == 275);
  soundClick();
  assert(waited == 310 && !buzzerIsActive());
  soundOK();
  assert(waited == 540 && !buzzerIsActive());
  soundError();
  assert(waited == 940 && !buzzerIsActive());
  soundStart();
  assert(waited == 1270 && !buzzerIsActive());
  soundFinish();
  assert(waited == 1670 && !buzzerIsActive());
  soundWarning();
  assert(waited == 2390 && currentHz == 0 && !buzzerIsActive());

  std::puts("Sound API tests passed");
}
