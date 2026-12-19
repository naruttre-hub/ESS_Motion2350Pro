// Mock test: exercises actual sketch setup and cube action; not a hardware test.
#include <Arduino.h>
#include <cassert>
#include <cstdio>
#include <vector>
#include <utility>
unsigned long now=0;
int mode[30]={}, level[30]={};
bool failAttach=false;
std::vector<std::pair<unsigned long,int>> events;
unsigned long millis() { return now; }
void delay(unsigned long ms) { now+=ms; }
void pinMode(int p,int m) { mode[p]=m; }
void digitalWrite(int p,int v) { level[p]=v; }
int digitalRead(int) { return HIGH; }
int analogRead(int) { return 0; }
void analogReadResolution(int) {}
void observePulse(int p,int us) { assert(p==7); events.emplace_back(now,us); }
void observeDetach(int p) { assert(p==7); events.emplace_back(now,-1); }
#include SKETCH
int main() {
  setup();
  assert(events.empty() && mode[7]==OUTPUT && level[7]==LOW);
  for(int i=0;i<2;++i) {
    events.clear();
    const auto start=now;
    ACTION();
    const std::vector<std::pair<unsigned long,int>> expected{
      {start,1833},{start,1833},{start+700,1250},
      {start+1200,1833},{start+1900,-1}
    };
    assert(events==expected);
    assert(now==start+1900 && mode[7]==OUTPUT && level[7]==LOW);
    delay(10000);
    assert(events==expected);
  }
  failAttach=true; events.clear();
  const auto start=now;
  ACTION();
  assert(events.empty() && now==start && mode[7]==OUTPUT && level[7]==LOW);
  #ifdef ESS_API
  failAttach=false;
  servoAttach(-1,150); servoAttach(8,150); servoWrite(8,90); servoDetach(8);
  assert(events.empty());
  servoAttach(7); assert(servoAttached(7));
  servoWrite(7,90); assert(events.back().second==1500);
  servoAttach(7,45); assert(events.back().second==1500);
  servoDetach(7); assert(!servoAttached(7) && level[7]==LOW);
  servoAttach(7,999); assert(events.back().second==2000); servoDetach(7);
  servoAttach(7,-999); assert(events.back().second==1000); servoDetach(7);
  #endif
  std::puts("Servo hotfix mock test passed");
}
