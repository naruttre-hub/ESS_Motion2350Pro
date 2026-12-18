#include <ESS_Motion2350Pro.h>

// Lift the wheels off the ground before testing.
// Press and release GP20 to run one low-power, bounded test on M1.
void setup() {
  motionBegin();
  motorResetAllConfig();
  motorSetLimit(M1, 120);
  motorSetRamp(M1, 500);
}

void loop() {
  waitSW_20();
  motorRun_time(M1, 100, 1000);
  motorStopAll();
}
