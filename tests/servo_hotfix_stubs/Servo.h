#pragma once
#include <cassert>
void observePulse(int pin, int us);
void observeDetach(int pin);
extern bool failAttach;
class Servo {
  bool active=false;
  int gpio=-1, lo=1000, hi=2000, pulse=1500;
public:
  int attach(int pin,int min,int max) { return attach(pin,min,max,pulse); }
  int attach(int pin,int min,int max,int initial) {
    assert(!active && pin>=0 && pin<8 && initial>=min && initial<=max);
    if(failAttach) return -1;
    gpio=pin; lo=min; hi=max; active=true;
    pulse=initial; observePulse(gpio,pulse); return pin;
  }
  bool attached() { return active; }
  void write(int angle) {
    assert(active && angle>=0 && angle<=180);
    pulse=lo+((hi-lo)*angle+90)/180; observePulse(gpio,pulse);
  }
  void detach() { assert(active); active=false; observeDetach(gpio); }
};
