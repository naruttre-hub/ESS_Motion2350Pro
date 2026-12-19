#include "ESS_Motion2350Pro.h"
#include <cassert>
#include <cstdio>
#include <vector>
#include <utility>

static uint32_t now;
static uint32_t trigger;
static int sensorSide;
static bool highBlack;
static int powers[4];
static std::vector<std::pair<int,int>> events;
unsigned long millis() { return now; }
void delay(unsigned long ms) { now += static_cast<uint32_t>(ms); }
void recordMotor(int ch, int p) { powers[ch] = p; events.emplace_back(ch,p); }
int lineReadLeft() { return sensorSide == 0 && now >= trigger ? (highBlack ? 3500 : 1000) : (highBlack ? 1000 : 3500); }
int lineReadRight() { return sensorSide == 1 && now >= trigger ? (highBlack ? 3500 : 1000) : (highBlack ? 1000 : 3500); }
void clear(uint32_t at, int side, bool high = false) {
  now=0; trigger=at; sensorSide=side; highBlack=high; events.clear();
  lineSetBlackHigh(high);
}
bool saw(int channel, int power) {
  for (auto event : events) if (event.first == channel && event.second == power) return true;
  return false;
}
bool stopped() { return powers[0] == 0 && powers[1] == 0; }
int main() {
  setDrive2WD(M1,M2);
  setDriveTrim(-10,5);
  clear(10,0);
  assert(!moveUntilBlack(100,100) && stopped() && !saw(0,90));
  lineSetThreshold(2075,3075);
  assert(moveUntilBlack(100,100) && saw(0,90) && saw(1,105) && stopped());
  clear(10,1);
  assert(moveUntilBlack(100,100) && stopped());
  clear(0,0);
  assert(moveUntilBlack(100,100) && !saw(0,90) && stopped());
  clear(9999,0);
  assert(!moveUntilBlack(100,100,12) && now==12 && stopped());
  clear(10,1,true);
  assert(moveUntilBlack(100,100,50) && stopped());
  clear(9999,0);
  assert(!moveUntilBlack(100,100,0) && !saw(0,90));
  setDriveTrim(100,100);
  clear(10,0);
  assert(moveUntilBlack(0,250) && !saw(0,100) && saw(1,255) && stopped());
  setDriveTrim(-10,5);
  clear(9999,0);
  moveForward(100,100);
  assert(powers[0]==100 && powers[1]==100);
  stopMotors();
  lineSetThreshold(-1,3075);
  clear(10,0);
  assert(!moveUntilBlack(100,100) && !saw(0,90) && stopped());
  std::puts("10 black-line trim mock scenarios passed");
}
