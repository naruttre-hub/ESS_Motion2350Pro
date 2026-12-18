#include <ESS_Motion2350Pro.h>

// Open Serial Monitor at 115200. No motor movement.
void setup() {
  motionBegin();
  Serial.begin(115200);
  setSWDebounce(20);
  Serial.println("GP20: click or hold; GP21: start timeout demo.");
}

void loop() {
  static bool reportedHold = false;

  if (isSWClicked(20)) Serial.println("GP20 clicked");
  if (isSWReleased(20)) reportedHold = false;
  if (isSWLongPressed(20, 1000) && !reportedHold) {
    reportedHold = true;
    Serial.println("GP20 held for 1 second");
  }

  if (isSWClicked(21)) {
    Serial.println("Press and release GP20 within 3 seconds.");
    bool completed = waitSWTimeout(20, 3000);
    Serial.println(completed ? "Completed" : "Timeout");
    // Reset polling state after the blocking demonstration.
    setSWDebounce(20);
    reportedHold = false;
  }
  delay(1);
}
