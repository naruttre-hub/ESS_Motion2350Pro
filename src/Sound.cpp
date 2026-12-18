#include "ESS_Motion2350Pro.h"

namespace {
constexpr int buzzerPin = 22;
constexpr uint32_t defaultHz = 1000;
constexpr uint32_t minHz = 31;
constexpr uint32_t maxHz = 10000;
uint32_t frequency = defaultHz;
bool active = false;

uint32_t boundedFrequency(uint32_t hz) {
  if (hz == 0) return 0;
  return hz < minHz ? minHz : hz > maxHz ? maxHz : hz;
}
}

void buzzerOff() {
  if (active) noTone(buzzerPin);
  active = false;
}

void buzzerOn() {
  if (frequency == 0) {
    buzzerOff();
    return;
  }
  tone(buzzerPin, static_cast<unsigned int>(frequency));
  active = true;
}

void buzzerSetFrequency(uint32_t hz) {
  frequency = boundedFrequency(hz);
  if (active) {
    if (frequency == 0) buzzerOff();
    else buzzerOn();
  }
}

int buzzerFrequency() {
  return static_cast<int>(frequency);
}

bool buzzerIsActive() { return active; }

void buzzerTone(uint32_t hz) {
  frequency = boundedFrequency(hz);
  buzzerOn();
}

void soundRest(uint32_t ms) {
  buzzerOff();
  if (ms > 0) delay(ms);
}

void buzzerTone(uint32_t hz, uint32_t ms) {
  frequency = boundedFrequency(hz);
  if (ms == 0) {
    buzzerOff();
    return;
  }
  buzzerOn();
  delay(ms);
  buzzerOff();
}

void beep(uint32_t hz, uint32_t ms) { buzzerTone(hz, ms); }
void beep() { beep(defaultHz, 100); }
void soundNote(uint32_t hz, uint32_t ms) { buzzerTone(hz, ms); }

void soundRepeat(uint32_t hz, uint32_t onMs, uint32_t offMs, int count) {
  if (count <= 0 || onMs == 0) {
    buzzerOff();
    return;
  }
  for (int i = 0; i < count; ++i) {
    soundNote(hz, onMs);
    soundRest(offMs);
  }
}

void soundClick() { beep(2000, 35); }

void soundOK() {
  soundNote(1047, 80);
  soundRest(30);
  soundNote(1568, 120);
}

void soundError() {
  soundNote(660, 150);
  soundRest(50);
  soundNote(330, 200);
}

void soundStart() {
  soundNote(523, 90);
  soundNote(659, 90);
  soundNote(784, 150);
}

void soundFinish() {
  soundNote(784, 100);
  soundNote(1047, 100);
  soundNote(1568, 200);
}

void soundWarning() { soundRepeat(1200, 120, 120, 3); }
