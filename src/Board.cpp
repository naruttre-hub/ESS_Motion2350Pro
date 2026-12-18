#include "ESS_Motion2350Pro.h"

namespace {
void waitStable(int pin, int level) {
  unsigned long start = millis();
  while (true) {
    if (digitalRead(pin) != level) start = millis();
    else if (millis() - start >= 20) return;
    delay(1);
  }
}

void waitButton(int pin) {
  waitStable(pin, LOW);
  waitStable(pin, HIGH);
}
}

void motionBegin() {
  stopMotors();
  pinMode(20, INPUT_PULLUP);
  pinMode(21, INPUT_PULLUP);
  analogReadResolution(12);
}

const char* motionVersion() { return "0.1.1"; }
void waitSW_20() { waitButton(20); }
void waitSW_21() { waitButton(21); }
int lineReadLeft() { return analogRead(26); }
int lineReadRight() { return analogRead(27); }
