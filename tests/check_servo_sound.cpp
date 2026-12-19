// Simulates the order of Servo and Buzzer calls in the new example.
// It does not simulate RP2350 PIO allocation or electrical behavior.
#include <Arduino.h>
#include <cassert>
#include <cstdio>
#include <utility>
#include <vector>
unsigned long now = 0;
int mode[30] = {}, level[30] = {};
bool failAttach = false, attached = false;
unsigned int currentHz = 0;
std::vector<std::pair<unsigned long, int>> pulses, sounds;
unsigned long millis() { return now; }
void delay(unsigned long ms) { now += ms; }
void pinMode(int p, int m) { mode[p] = m; }
void digitalWrite(int p, int v) { level[p] = v; }
int digitalRead(int) { return HIGH; }
int analogRead(int) { return 0; }
void analogReadResolution(int) {}
void observePulse(int p, int us) {
  assert(p == 7 && currentHz == 0);
  attached = true;
  pulses.emplace_back(now, us);
}
void observeDetach(int p) {
  assert(p == 7 && currentHz == 0);
  attached = false;
  pulses.emplace_back(now, -1);
}
void tone(uint8_t pin, unsigned int hz, unsigned long duration) {
  assert(pin == 22 && hz > 0 && duration == 0);
  assert(!attached && mode[7] == OUTPUT && level[7] == LOW);
  currentHz = hz;
  sounds.emplace_back(now, hz);
}
void noTone(uint8_t pin) {
  assert(pin == 22 && !attached);
  currentHz = 0;
  sounds.emplace_back(now, 0);
}
#include "examples/07_Servo_With_Sound/07_Servo_With_Sound.ino"
int main() {
  setup();
  assert(pulses.empty() && sounds.empty() && level[7] == LOW);
  for (int i = 0; i < 2; ++i) {
    const auto start = now;
    pulses.clear(); sounds.clear();
    runMission();
    const auto t = start + 330;
    const std::vector<std::pair<unsigned long, int>> expected{
      {t,1833},{t,1833},{t+700,1250},{t+1200,1833},{t+1900,-1}
    };
    assert(pulses == expected);
    assert(sounds.size() == 12);
    assert(sounds[0].first == start && sounds[0].second == 523);
    assert(sounds[5].first == t && sounds[5].second == 0);
    assert(sounds[6].first == t+1900 && sounds[6].second == 784);
    assert(now == t+2300 && !attached && !buzzerIsActive() && level[7] == LOW);
    delay(10000);
    assert(pulses == expected && sounds.size() == 12);
  }
  failAttach = true;
  pulses.clear(); sounds.clear();
  const auto start = now;
  runMission();
  assert(pulses.empty() && sounds.size() == 10);
  assert(sounds[6].first == start+330 && sounds[6].second == 660);
  assert(now == start+730 && !attached && !buzzerIsActive() && level[7] == LOW);
  std::puts("Servo + sound order test passed");
}
