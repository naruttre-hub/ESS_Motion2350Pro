#include <ESS_Motion2350Pro.h>

const int buttonPin = 20;

void waitForStartButton() {
  waitSW_20();  // รอให้กดแล้วปล่อย GP20
}

void setup() {
  motionBegin();  // เตรียมบอร์ดครั้งเดียว
  pinMode(buttonPin, INPUT_PULLUP);
  pinMode(0, OUTPUT);
}
void loop() {
  waitForStartButton();
  digitalWrite(0, HIGH);
  delay(1000);
  digitalWrite(0, LOW);
}
