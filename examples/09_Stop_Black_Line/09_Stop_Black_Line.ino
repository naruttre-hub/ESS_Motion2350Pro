#include <ESS_Motion2350Pro.h>

// ใส่ Threshold จากบท 05 (ค่า -1 ป้องกันรถวิ่งก่อนปรับเทียบ)
const int leftThreshold = -1;
const int rightThreshold = -1;

void setup() {
  motionBegin();
  setDrive2WD(M1, M2);
  lineSetThreshold(leftThreshold, rightThreshold);
  lineSetBlackHigh(false);  // พื้นดำให้ค่าต่ำกว่าพื้นขาว
  setDriveTrim(0, 0);       // ปรับตามกำลังมอเตอร์จริง
}

void loop() {
  waitSW_20();
  moveUntilBlack(100, 100); // ใช้ Trim; หยุดเมื่อพบดำหรือครบ 3 วินาที
}
