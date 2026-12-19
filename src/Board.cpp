#include "ESS_Motion2350Pro.h"
#include <Servo.h>

namespace {
Servo servos[8];

bool validServoPin(int pin) { return pin >= 0 && pin < 8; }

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

const char* motionVersion() { return "0.1.3"; }
void waitSW_20() { waitButton(20); }
void waitSW_21() { waitButton(21); }
int lineReadLeft() { return analogRead(26); }
int lineReadRight() { return analogRead(27); }

void servoAttach(int pin) {
  if (!validServoPin(pin) || servos[pin].attached()) return;
  servos[pin].attach(pin, 1000, 2000);
  if (!servos[pin].attached()) {
    pinMode(pin, OUTPUT);
    digitalWrite(pin, LOW);
  }
}

void servoAttach(int pin, int initialAngle) {
  if (!validServoPin(pin) || servos[pin].attached()) return;
  const int angle = constrain(initialAngle, 0, 180);
  const int initialUs = 1000 + (1000 * angle + 90) / 180;
  servos[pin].attach(pin, 1000, 2000, initialUs);
  if (!servos[pin].attached()) {
    pinMode(pin, OUTPUT);
    digitalWrite(pin, LOW);
  }
}

bool servoAttached(int pin) {
  return validServoPin(pin) && servos[pin].attached();
}

void servoWrite(int pin, int angle) {
  if (servoAttached(pin)) servos[pin].write(constrain(angle, 0, 180));
}

void servoDetach(int pin) {
  if (!servoAttached(pin)) return;
  servos[pin].detach();
  pinMode(pin, OUTPUT);
  digitalWrite(pin, LOW);
}
