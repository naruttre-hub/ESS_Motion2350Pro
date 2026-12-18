#include <ESS_Motion2350Pro.h>

// Onboard RGB LEDs; no external wiring or motor movement.
void setup() {
  motionBegin();
  rgbBrightness(25);
  rgbStatus(1);
}

void loop() {
  waitSW_20();
  rgbSet(0,255,0,0);
  rgbSet(1,0,0,255);
  delay(1000);
  rgbFade(0,0x00FF00,1000);
  rgbBlink(1,0xFFFFFF,200,3);
  rgbRainbow(1500);
  rgbStatus(5);
  delay(1000);
  rgbOffAll();
}
