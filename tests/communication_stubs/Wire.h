#pragma once
#include "Arduino.h"
#include <vector>
class TwoWire {
public:
  bool started=false, timeout=false, nextTimeout=false, lastStop=true;
  uint8_t error=0,address=0;
  uint32_t clock=100000;
  std::vector<uint8_t> written;
  std::deque<uint8_t> queue;
  bool setSDA(int) { return true; }
  bool setSCL(int) { return true; }
  void begin() { started=true; }
  void end() { started=false; }
  void setClock(uint32_t hz) { clock=hz; }
  void setTimeout(uint32_t,bool) {}
  void clearTimeoutFlag() { timeout=false; }
  bool getTimeoutFlag() { return timeout; }
  void beginTransmission(uint8_t a) { address=a; written.clear(); }
  size_t write(uint8_t v) { written.push_back(v); return 1; }
  size_t write(const uint8_t* p,size_t n) { for(size_t i=0;i<n;++i)write(p[i]); return n; }
  uint8_t endTransmission(bool stop) { lastStop=stop; timeout=nextTimeout; nextTimeout=false; return error; }
  size_t requestFrom(uint8_t a,size_t n,bool) { address=a; timeout=nextTimeout; nextTimeout=false; return n<queue.size()?n:queue.size(); }
  int available() { return static_cast<int>(queue.size()); }
  int read() { if(queue.empty())return -1; int v=queue.front(); queue.pop_front(); return v; }
};
extern TwoWire Wire,Wire1;
