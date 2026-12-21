/*
  ESS_Motion2350Pro — Lesson 10: Final Mission
  ภารกิจ: กดปุ่มเริ่ม -> เคลื่อนที่จนพบเส้นดำ -> หยุด
  หมายเหตุ: ต้องปรับ leftThreshold/rightThreshold จากผลวัดจริงก่อนใช้งาน
*/
#include <ESS_Motion2350Pro.h>

const int leftThreshold = -1;   // ใส่ค่า threshold จริงจากบท 05 (0-4095)
const int rightThreshold = -1;  // ใส่ค่า threshold จริงจากบท 05 (0-4095)
const bool leftBlackIsLow = true;
const bool rightBlackIsLow = true;

bool calibrationReady() {
  return leftThreshold >= 0 && leftThreshold <= 4095 &&
         rightThreshold >= 0 && rightThreshold <= 4095;
}

bool isBlack(int value, int threshold, bool blackIsLow) {
  return blackIsLow ? value <= threshold : value >= threshold;
}

bool moveUntilBlackLocal(int leftSpeed, int rightSpeed) {
  stopMotors();
  if (!calibrationReady()) return false;

  const unsigned long start = millis();
  drive(constrain(leftSpeed, 0, 255), constrain(rightSpeed, 0, 255));

  while (millis() - start < 3000UL) {
    const bool left = isBlack(lineReadLeft(), leftThreshold, leftBlackIsLow);
    const bool right = isBlack(lineReadRight(), rightThreshold, rightBlackIsLow);
    if (left || right) {
      stopMotors();
      return true;
    }
    delay(5);
  }

  stopMotors(); // Timeout: ไม่พบเส้นภายใน 3 วินาที
  return false;
}

void setup() {
  motionBegin();
  setDrive2WD(M1, M2); // รถ 2 ล้อ: M1 ซ้าย, M2 ขวา
}

void loop() {
  waitSW_20(); // ต้องกดและปล่อยปุ่ม GP20
  moveUntilBlackLocal(100, 100);
  stopMotors();
}
