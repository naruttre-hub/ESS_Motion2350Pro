/*
  =====================================================================
  ESS_Motion2350Pro — บทเรียน 11: โครงงานบูรณาการ (Final Integrated Project)
  =====================================================================

  เป้าหมาย:
  สร้างหุ่นยนต์ 2 ล้อที่รอปุ่มเริ่ม เคลื่อนที่ ตรวจจับเส้นสีดำ
  หยุดมอเตอร์ แล้วสั่ง Servo ทำภารกิจ

  ลำดับการเรียนรู้:
  1) เตรียมไลบรารีและกำหนดรถ 2WD
  2) เริ่มต้นระบบด้วย motionBegin()
  3) กำหนดค่าปรับเทียบเซนเซอร์จากบท 05
  4) รอปุ่มด้วย waitSW_20()
  5) อ่านเซนเซอร์ด้วย lineReadLeft()/lineReadRight()
  6) ขับมอเตอร์ด้วย drive() และหยุดด้วย stopMotors()
  7) ควบคุม Servo ด้วย servoAttach()/servoWrite()
  8) รวมทุกส่วนเป็นภารกิจเดียว พร้อม Timeout และตรวจสอบความปลอดภัย

  ฮาร์ดแวร์ตามตัวอย่าง:
  - Cytron MOTION 2350 Pro
  - มอเตอร์ซ้าย M1, มอเตอร์ขวา M2 (ระบบ 2WD)
  - ปุ่มเริ่ม GP20 (INPUT_PULLUP โดย motionBegin)
  - เซนเซอร์เส้นซ้าย GP26, ขวา GP27 (อ่านผ่าน API ของไลบรารี)
  - Servo GP7

  ก่อนใช้งานจริง:
  - ยกล้อพ้นพื้นขณะทดสอบครั้งแรก
  - ตรวจทิศทางมอเตอร์ซ้าย/ขวาและยืนยันว่า stopMotors() หยุดได้จริง
  - ปรับ threshold แยกซ้าย/ขวาจากค่าที่อ่านบนพื้นขาวและพื้นดำ
  - ตั้ง leftBlackIsLow/rightBlackIsLow ให้ตรงกับเซนเซอร์จริง
  - อย่าใช้ค่า -1: โปรแกรมจะไม่สั่งให้หุ่นยนต์เคลื่อนที่จนกว่าจะตั้ง threshold ถูกต้อง
  - ใช้แหล่งจ่ายไฟ Servo ที่เหมาะสมและต่อกราวด์ร่วมตามข้อกำหนดอุปกรณ์

  วิธีปรับเทียบ:
  1. เปิด Serial Monitor และใช้สเก็ตช์บท 05 อ่าน lineReadLeft()/lineReadRight()
  2. จดค่าพื้นขาวและพื้นดำของเซนเซอร์แต่ละข้าง
  3. เลือก threshold ระหว่างสองค่านั้น (ตัวอย่าง: ขาว 3000, ดำ 900
     เลือกประมาณ 1950) ตัวเลขนี้เป็นเพียงตัวอย่าง ห้ามคัดลอกโดยไม่วัดจริง
  4. หากค่าพื้นดำต่ำกว่า ให้กำหนด blackIsLow = true
     หากค่าพื้นดำสูงกว่า ให้กำหนด blackIsLow = false

  แบบฝึกหัด:
  A. ปรับความเร็วซ้าย/ขวาให้หุ่นยนต์วิ่งตรง
  B. เปลี่ยนเวลาหมดอายุจาก 3000 ms เป็นค่าที่เหมาะกับสนาม
  C. ให้หุ่นยนต์หยุดเมื่อเซนเซอร์ทั้งสองพบเส้นพร้อมกัน
  D. เพิ่มการถอยหลังหรือเลี้ยวหลังทำภารกิจ โดยใช้ API ในบท 06

  API ที่ใช้ในบทนี้ (ตรวจสอบจาก src/ESS_Motion2350Pro.h):
  motionBegin, setDrive2WD, waitSW_20, lineReadLeft, lineReadRight,
  drive, stopMotors, servoAttach, servoWrite

  ---------------------------------------------------------------------
  โค้ดฉบับสมบูรณ์อยู่ด้านล่าง: บันทึกไฟล์นี้เป็น 11_Final_Integrated_Project.ino
  ---------------------------------------------------------------------
*/
#include <ESS_Motion2350Pro.h>

// 1) ค่าปรับเทียบเซนเซอร์: แก้เป็นค่าที่วัดได้จริง (ช่วง 0-4095)
const int leftThreshold = -1;
const int rightThreshold = -1;

// true = ค่าพื้นดำต่ำกว่าพื้นขาว, false = ค่าพื้นดำสูงกว่า
const bool leftBlackIsLow = true;
const bool rightBlackIsLow = true;

// 2) ค่าการเคลื่อนที่และ Servo
const int leftSpeed = 100;
const int rightSpeed = 100;
const unsigned long travelTimeoutMs = 3000UL;
const int servoPin = 7;
const int servoReadyAngle = 45;
const int servoActionAngle = 135;

bool calibrationReady() {
  return leftThreshold >= 0 && leftThreshold <= 4095 &&
         rightThreshold >= 0 && rightThreshold <= 4095;
}

bool isBlack(int sensorValue, int threshold, bool blackIsLow) {
  return blackIsLow ? sensorValue <= threshold : sensorValue >= threshold;
}

// คืนค่า true เมื่อพบเส้นดำ และ false เมื่อหมดเวลา/ยังไม่ได้ปรับเทียบ
bool moveUntilBlack() {
  stopMotors();

  if (!calibrationReady()) {
    return false; // ป้องกันไม่ให้รถวิ่งด้วยค่า threshold ที่ยังไม่ตั้ง
  }

  const unsigned long startTime = millis();
  drive(constrain(leftSpeed, 0, 255), constrain(rightSpeed, 0, 255));

  while (millis() - startTime < travelTimeoutMs) {
    const int leftValue = lineReadLeft();
    const int rightValue = lineReadRight();

    const bool leftDetected =
      isBlack(leftValue, leftThreshold, leftBlackIsLow);
    const bool rightDetected =
      isBlack(rightValue, rightThreshold, rightBlackIsLow);

    if (leftDetected || rightDetected) {
      stopMotors();
      return true;
    }

    delay(5); // ลดการอ่านถี่เกินไป
  }

  stopMotors(); // หยุดเสมอเมื่อครบเวลา
  return false;
}

void performServoAction() {
  servoWrite(servoPin, servoActionAngle);
  delay(500);
  servoWrite(servoPin, servoReadyAngle);
  delay(500);
}

void setup() {
  motionBegin();             // เตรียมปุ่ม, ADC และหยุดมอเตอร์
  setDrive2WD(M1, M2);       // กำหนด M1 ซ้าย, M2 ขวา
  servoAttach(servoPin);
  servoWrite(servoPin, servoReadyAngle);
}

void loop() {
  waitSW_20();               // รอกดและปล่อยปุ่มเริ่ม

  if (moveUntilBlack()) {    // ทำภารกิจเฉพาะเมื่อพบเส้นดำ
    performServoAction();
  }

  stopMotors();              // ยืนยันหยุดมอเตอร์ทุกครั้ง
}
