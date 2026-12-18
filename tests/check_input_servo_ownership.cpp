#include "ESS_Motion2350Pro.h"
#include <cassert>
#include <cstdio>

int attachFailures=0;
unsigned long millis() { return 0; }
void delay(unsigned long) {}
void pinMode(int pin,int) { assert(pin>=0 && pin<8); }
int digitalRead(int pin) { assert(pin>=0 && pin<8); return HIGH; }
void pulse(int pin,int) { assert(pin>=0 && pin<8); }

int main() {
  servoAttach(0);
  assert(servoAttached(0));
  inputBegin(0,true);
  assert(!inputConfigured(0));
  servoDetach(0);
  inputBegin(0,true);
  assert(inputConfigured(0));
  servoAttach(0);
  assert(!servoAttached(0));
  servo360Attach(0,1500);
  assert(!servoAttached(0));
  inputDetach(0);
  servo360Attach(0,1500);
  assert(servoAttached(0));
  inputBegin(0,false);
  assert(!inputConfigured(0));
  servoDetach(0);
  inputBegin(0,false);
  assert(inputConfigured(0));
  inputDetach(0);
  std::puts("Input and servo ownership tests passed");
}
