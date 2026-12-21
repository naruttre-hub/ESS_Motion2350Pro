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
    ledOff(servoPin);
    return false;
  }
  servoWrite(servoPin, readyAngle);
  delay(700);
  servoWrite(servoPin, kickAngle);
  delay(500);
  servoWrite(servoPin, readyAngle);
  delay(700);
  servoDetach(servoPin);
  // The ownership manager releases GP7 as INPUT. Drive it LOW only via the LED owner.
  ledOff(servoPin);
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
  ledOff(servoPin);
}

void loop() {
  waitSW_20();
  runMission();
}
