#include <ESS_Motion2350Pro.h>

// External active-HIGH LEDs with current-limiting resistors on GP0 and GP1.
// Do not attach servos or other peripherals to these pins in this sketch.
const int firstLED = 0;
const int secondLED = 1;

void setup() {
  motionBegin();
  ledBlink(firstLED, 200, 200, 3);
  ledBlinkStart(firstLED, 300, 300);
  ledBlinkStart(secondLED, 100, 700);
}

void loop() {
  // Update both LEDs without blocking.
  ledUpdate();
}
