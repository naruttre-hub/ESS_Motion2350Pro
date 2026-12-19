#include <ESS_Motion2350Pro.h>

// GP22: onboard buzzer; GP7: MG90S cube kicker.
// Sound only before Servo attach and after detach; no motor movement.
// First test with Servo disconnected, then calibrate with the horn removed.
const int servoPin = 7;
const int readyAngle = 150;
const int kickAngle = 45;

bool kickCube() {
  servoAttach(servoPin, readyAngle);
  if (!servoAttached(servoPin)) {
    pinMode(servoPin, OUTPUT);
    digitalWrite(servoPin, LOW);
    return false;
  }
  servoWrite(servoPin, readyAngle);
  delay(700);
  servoWrite(servoPin, kickAngle);
  delay(500);
  servoWrite(servoPin, readyAngle);
  delay(700);
  servoDetach(servoPin);
  return true;
}

void runMission() {
  soundStart();    // Finish sound BEFORE attaching Servo.
  if (kickCube()) {
    soundFinish(); // GP7 is already LOW.
  } else {
    soundError();
  }
}

void setup() {
  motionBegin();
  pinMode(servoPin, OUTPUT);
  digitalWrite(servoPin, LOW);
}

void loop() {
  waitSW_20();
  runMission();
}
