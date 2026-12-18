#include <ESS_Motion2350Pro.h>

// Positional servo on GP7. Check the mechanical travel and power supply.
// Disconnect the horn/linkage for the first test. No wheel movement.
const int servoPin = 7;

void setup() {
  motionBegin();
  servoSetRange(servoPin, 45, 135);
  servoSetHome(servoPin, 90);
  servoAttach(servoPin);
  servoHome(servoPin);
}

void loop() {
  waitSW_20();
  servoMove_time(servoPin, 45, 600);
  delay(300);
  servoMove_time(servoPin, 135, 1200);
  delay(300);
  servoMove_time(servoPin, 90, 600);
}
