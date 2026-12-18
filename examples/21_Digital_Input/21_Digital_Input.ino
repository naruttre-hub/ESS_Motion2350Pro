#include <ESS_Motion2350Pro.h>

// External push button: GP0 to GND when pressed.
// GP0 must not be connected to a servo or other output.
// For external sensors, use 3.3 V-compatible logic and common ground.
const int sensorPin = 0;

void setup() {
  motionBegin();
  Serial.begin(115200);
  inputBegin(sensorPin, true);
  inputSetDebounce(sensorPin, 20);
  inputCountEdge(sensorPin, FALLING);
  inputEnableCounter(sensorPin, true);
}

void loop() {
  inputUpdateAll();
  if (inputFell(sensorPin)) {
    Serial.print("Press count: ");
    Serial.println(inputCounter(sensorPin));
  }
  if (inputRose(sensorPin)) {
    Serial.println("Released");
  }
  delay(1);
}
