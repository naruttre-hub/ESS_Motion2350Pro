#include <ESS_Motion2350Pro.h>

// Timing self-check. No movement commands.
void check(const char* label, bool passed) {
  Serial.print(label);
  Serial.println(passed ? ": PASS" : ": FAIL");
}

void setup() {
  motionBegin();
  Serial.begin(115200);
}

void loop() {
  waitSW_20(); // Open Serial Monitor, then press and release GP20.
  timerStart(0);
  wait(30);
  check("Timer 0 elapsed", timerElapsed(0, 30));

  timerStart(1);
  wait_us(1000);
  check("Timer 1 elapsed", timerElapsed(1, 1));
  check("Independent timers", timerRead(0) >= 30);

  timerReset(0);
  check("Reset timer 0", !timerElapsed(0, 1000));
  check("Invalid negative slot", timerRead(-1) == 0 && !timerElapsed(-1, 0));
  check("Invalid upper slot", timerRead(8) == 0 && !timerElapsed(8, 0));
  check("Timer 7 not started", timerRead(7) == 0 && !timerElapsed(7, 0));

  Serial.println("Press GP20 to repeat.");
}
