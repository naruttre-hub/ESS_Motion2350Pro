#include <ESS_Motion2350Pro.h>

// Requires the VIN measurement solder bridge on GP29.
// Confirm voltage against a multimeter. USB may mask low battery voltage.
// No motor movement.
void setup() {
  motionBegin();
  Serial.begin(115200);
  vinSetScale(6.1f);
  vinSetFilter(0.25f);
  vinSetInterval(100);
}
void loop() {
  vinUpdate();
  if (batteryReadingValid()) {
    Serial.print("VIN mV: ");
    Serial.println(vinFilteredMv());
  } else {
    Serial.println("VIN reading unavailable");
  }
  delay(100);
}
