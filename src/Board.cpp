#include "ESS_Motion2350Pro.h"
#include "PinUseInternal.h"

void motionBegin() {
  motorStopAll();
  for(int pin=20;pin<=21;++pin)
    if(ess_detail::emergencyPin()!=pin) pinMode(pin, INPUT_PULLUP);
  adcSetResolution(12);
}

const char* motionVersion() { return "0.1.1"; }
