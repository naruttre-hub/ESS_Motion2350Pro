#include <ESS_Motion2350Pro.h>
// PID demonstration only. No motor movement.
void setup(){
  motionBegin();
  Serial.begin(115200);
  pidBegin(0,2.0f,0.1f,0.0f);
  pidSetTarget(0,100);
  pidSetLimits(0,-100,100);
}
void loop(){
  Serial.println(pidStep(0,80));
  delay(100);
}
