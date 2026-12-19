#include <ESS_Motion2350Pro.h>

// Onboard buzzer on GP22. Set the physical switch to enable the buzzer.
// GP20 plays a success signal; GP21 plays a warning.
// No motor movement.
void setup() {
  motionBegin();
  soundStart();
}

void loop() {
  if (digitalRead(20) == LOW) {
    waitSW_20();
    soundOK();
  }
  if (digitalRead(21) == LOW) {
    waitSW_21();
    soundWarning();
  }
  delay(1);
}
