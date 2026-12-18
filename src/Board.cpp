#include "ESS_Motion2350Pro.h"

void motionBegin() {
  motorStopAll();
  pinMode(20, INPUT_PULLUP);
  pinMode(21, INPUT_PULLUP);
  adcSetResolution(12);
}

const char* motionVersion() { return "0.1.1"; }
