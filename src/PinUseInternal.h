#pragma once
#include <stdint.h>

// Internal single-threaded ownership ledger. No public API additions.
namespace ess_detail {
enum class PinOwner : uint8_t {
  Free, Led, Input, Servo, I2C, UART, SPI, ChipSelect, Sonar,
  Motor, Button, Emergency, Buzzer, RGB, USBHost, Line, VIN, Reserved
};
using PinRelease = void (*)(int);
struct PinRecord {
  PinOwner owner = PinOwner::Free;
  PinRelease release = nullptr;
};
inline bool externalPin(int pin) {
  return (pin>=0 && pin<=7) || (pin>=16 && pin<=19);
}
inline PinRecord* pinRecords() {
  static PinRecord records[20];
  return records;
}
inline int& emergencyPin() {
  static int pin = -1;
  return pin;
}
inline uint32_t& buttonOwnershipEpoch() { static uint32_t epoch=0; return epoch; }
inline PinOwner pinOwner(int pin) {
  if(externalPin(pin)) return pinRecords()[pin].owner;
  if(pin>=8 && pin<=15) return PinOwner::Motor;
  if(pin==20 || pin==21) return emergencyPin()==pin?PinOwner::Emergency:PinOwner::Button;
  if(pin==22) return PinOwner::Buzzer;
  if(pin==23) return PinOwner::RGB;
  if(pin==24 || pin==25) return PinOwner::USBHost;
  if(pin==26 || pin==27) return PinOwner::Line;
  if(pin==29) return PinOwner::VIN;
  return PinOwner::Reserved; // GP28 and invalid pins.
}
inline bool dynamicOwner(PinOwner owner) {
  return owner>=PinOwner::Led && owner<=PinOwner::Sonar;
}
inline bool canClaimPin(int pin, PinOwner owner) {
  if(!externalPin(pin) || !dynamicOwner(owner)) return false;
  if((owner==PinOwner::Led || owner==PinOwner::Input ||
      owner==PinOwner::Servo || owner==PinOwner::Sonar) && pin>7) return false;
  const PinOwner previous=pinOwner(pin);
  return previous==PinOwner::Free || previous==owner ||
         (previous==PinOwner::Led && owner!=PinOwner::Led);
}
inline bool claimPin(int pin, PinOwner owner, PinRelease release=nullptr) {
  if(!canClaimPin(pin,owner)) return false;
  PinRecord& record=pinRecords()[pin];
  if(record.owner!=owner && record.release) record.release(pin);
  record.owner=owner;
  record.release=release;
  return true;
}
inline bool releasePin(int pin,PinOwner owner) {
  if(!externalPin(pin)||!dynamicOwner(owner)||pinOwner(pin)!=owner) return false;
  pinRecords()[pin]=PinRecord{};
  return true;
}
// Validate the entire pin set before changing any record or GPIO.
// Same-owner reuse supports sonar reconfiguration. No concurrent callers.
inline bool canClaimPins(const int* pins,int count,PinOwner owner) {
  if(!pins||count<=0||count>8) return false;
  for(int i=0;i<count;++i) {
    if(!canClaimPin(pins[i],owner)) return false;
    for(int j=0;j<i;++j) if(pins[i]==pins[j]) return false;
  }
  return true;
}
inline bool claimPins(const int* pins,int count,PinOwner owner) {
  if(!canClaimPins(pins,count,owner)) return false;
  for(int i=0;i<count;++i) claimPin(pins[i],owner);
  return true;
}
inline bool inputReserved(int pin) { return pinOwner(pin)==PinOwner::Input; }
inline bool communicationReserved(int pin) {
  const PinOwner owner=pinOwner(pin);
  return owner==PinOwner::I2C || owner==PinOwner::UART ||
         owner==PinOwner::SPI || owner==PinOwner::ChipSelect || owner==PinOwner::Sonar;
}
// Internal compatibility helper for existing isolated tests.
inline void reserveInput(int pin,bool on) {
  if(on) claimPin(pin,PinOwner::Input); else releasePin(pin,PinOwner::Input);
}
}
