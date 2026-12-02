const int buttonPin = 20;

void waitSW_20() {
  while (true) {
    while (digitalRead(buttonPin) == HIGH) delay(5);
    delay(20);
    if (digitalRead(buttonPin) == LOW) break;
  }
  while (true) {
    while (digitalRead(buttonPin) == LOW) delay(5);
    delay(20);
    if (digitalRead(buttonPin) == HIGH) break;
  }
}

void setup() {
  pinMode(buttonPin, INPUT_PULLUP);
  pinMode(0, OUTPUT);
}
void loop() {
  waitSW_20();
  digitalWrite(0, HIGH);
  delay(1000);
  digitalWrite(0, LOW);
}
