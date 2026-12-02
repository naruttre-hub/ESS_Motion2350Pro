#include <ESS_Motion2350Pro.h>

const int sensorPin1 = 26;
const int sensorPin2 = 27;

void setup() {
  motionBegin();  // เตรียมบอร์ดครั้งเดียว
  Serial.begin(115200);
  analogReadResolution(12);
}

void loop() {
  int sensorValue1 = analogRead(sensorPin1);
  int sensorValue2 = analogRead(sensorPin2);
  Serial.print("GP26 = ");
  Serial.print(sensorValue1);
  Serial.print("    GP27 = ");
  Serial.println(sensorValue2);
  delay(1000);
}
