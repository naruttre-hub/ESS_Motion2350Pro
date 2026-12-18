#pragma once
#include <cassert>
extern int attachFailures;
void pulse(int pin,int us);
class Servo {
  bool active = false;
  int pin = -1;
  int lo = 1000, hi = 2000, value = 1500;
public:
  int attach(int p,int a,int b,int initial) {
    assert(p>=0 && p<8 && !active && a<b);
    assert(initial>=a && initial<=b);
    if (attachFailures>0) { --attachFailures; return -1; }
    pin=p; lo=a; hi=b; active=true;
    writeMicroseconds(initial);
    return p;
  }
  bool attached() { return active; }
  void detach() { assert(active); active=false; }
  void writeMicroseconds(int us) {
    assert(active && us>=lo && us<=hi);
    value=us; pulse(pin,us);
  }
  int readMicroseconds() { return value; }
};
