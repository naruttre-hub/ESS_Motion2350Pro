const int buttonPin = 20;
const int ledPin = 0;
void setup() {
  pinMode(buttonPin, INPUT_PULLUP);
  pinMode(ledPin, OUTPUT);
}
void loop() {
  bool isPressed = (digitalRead(buttonPin) == LOW);
  if (isPressed) {
    digitalWrite(ledPin, HIGH);
  } else {
    digitalWrite(ledPin, LOW);
  }
}
