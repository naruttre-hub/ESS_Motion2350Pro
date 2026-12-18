#include <ESS_Motion2350Pro.h>

// I2C on GP16 (SDA) and GP17 (SCL), 3.3 V-compatible devices.
// Use suitable pull-ups to 3.3 V. No motor movement.
void setup() {
  motionBegin();
  serialBegin(115200);
  debugEnable(true);
  debugSetTimestamp(true);
  i2cBegin(16,17);
  i2cSetClock(100000);
}

void loop() {
  waitSW_20();
  debugPrintln("I2C scan");
  int found=0;
  for(int address=8;address<=119;++address) {
    if(i2cProbe(address)) {
      serialPrint("Address: 0x");
      debugHex(address);
      ++found;
    }
  }
  debugValue("Devices",found);
}
