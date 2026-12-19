/*
  =====================================================================
  ESS_Motion2350Pro — บทเรียน 11: โครงงานบูรณาการ (Final Integrated Project)
  =====================================================================

  เป้าหมายปลายทาง
  นักเรียนเขียนโปรแกรมหุ่นยนต์ 2WD ที่:
  1. รอให้กดและปล่อยปุ่ม GP20
  2. เคลื่อนที่ไปข้างหน้าด้วยความเร็วซ้าย/ขวาที่กำหนดแยกกัน
  3. ตรวจจับเส้นสีดำด้วยเซนเซอร์ GP26 และ GP27
  4. หยุดมอเตอร์เมื่อเซนเซอร์ข้างใดข้างหนึ่งพบเส้นดำ
  5. สั่ง Servo GP7 ทำงานจาก 150 ไป 45 องศา แล้วกลับ 150 องศา ก่อนหยุดส่งพัลส์
  6. หยุดมอเตอร์เสมอเมื่อจบภารกิจหรือเกิด Timeout

  ฮาร์ดแวร์:
  - บอร์ด Cytron MOTION 2350 Pro
  - มอเตอร์ซ้าย M1, มอเตอร์ขวา M2 (2WD)
  - ปุ่มเริ่ม GP20
  - เซนเซอร์เส้นซ้าย GP26, ขวา GP27
  - Servo GP7

  ---------------------------------------------------------------------
  ขั้นตอนที่ 1 — ทบทวนความรู้จากบทก่อนหน้า
  ---------------------------------------------------------------------
  บท 01: setup() ทำงานครั้งเดียว, loop() ทำงานซ้ำ
  บท 02–03: เอาต์พุตมอเตอร์และการอ่านปุ่ม
  บท 04: การสร้างฟังก์ชัน waitSW_20() ด้วยตนเอง
  บท 05: อ่าน ADC 12 บิตและวัดค่าพื้นขาว/ดำ
  บท 06: ควบคุมมอเตอร์และชดเชยความเร็วซ้าย/ขวา
  บท 07: ควบคุม Servo
  บท 08: รวมปุ่ม มอเตอร์ และ Servo
  บท 09–10: ตรวจจับเส้นดำและหยุดอย่างปลอดภัย

  ขั้นตอนที่ 2 — เตรียมไลบรารีและผังมอเตอร์
  #include <ESS_Motion2350Pro.h>
  ใน setup() เรียก motionBegin(); และ setDrive2WD(M1, M2);
  M1 คือฝั่งซ้าย และ M2 คือฝั่งขวา ตามผังรถที่กำหนดในบทเรียนนี้

  ขั้นตอนที่ 3 — ปรับเทียบเซนเซอร์ก่อนให้รถเคลื่อนที่
  เปิดสเก็ตช์บท 05 และอ่านค่าพื้นขาวกับพื้นดำของ GP26/GP27
  จดค่าของแต่ละข้างแยกกัน แล้วกรอกลง leftThreshold/rightThreshold
  ถ้าค่าพื้นดำต่ำกว่าพื้นขาว ให้กำหนด blackIsLow = true
  ถ้าค่าพื้นดำสูงกว่าพื้นขาว ให้กำหนด blackIsLow = false
  ค่า -1 เป็นค่าเริ่มต้นเพื่อป้องกันรถวิ่ง ห้ามใช้เป็นค่าปรับเทียบจริง

  ขั้นตอนที่ 4 — สร้างเงื่อนไขตรวจจับเส้น
  isBlack(value, threshold, blackIsLow) เปรียบเทียบค่าที่อ่านได้กับ threshold
  แยกค่าของเซนเซอร์ซ้ายและขวา เพราะ threshold และขั้วสัญญาณอาจต่างกัน

  ขั้นตอนที่ 5 — สร้างฟังก์ชัน moveUntilBlack()
  ตรวจสอบ Calibration ก่อนสั่งมอเตอร์
  ใช้ drive(leftSpeed, rightSpeed) เพื่อกำหนดความเร็วแยกซ้าย/ขวา
  อ่าน lineReadLeft() และ lineReadRight() ซ้ำใน while
  หากพบเส้นดำด้านใดด้านหนึ่ง ให้ stopMotors() และคืนค่า true
  หากครบ travelTimeoutMs แล้วยังไม่พบเส้น ให้หยุดและคืนค่า false

  ขั้นตอนที่ 6 — สร้างฟังก์ชันทำงาน Servo
  ตั้ง GP7 เป็น LOW ใน setup() โดยยังไม่ Attach
  เมื่อพบเส้นแล้วจึงเรียก servoAttach(7, 150) ตรวจ servoAttached(7)
  รอ 700 ms → servoWrite(7, 45) รอ 500 ms → servoWrite(7, 150)
  รอ 700 ms → servoDetach(7) เพื่อหยุดพัลส์และดึง GP7 เป็น LOW
  ใช้เฉพาะเมื่อแขนสามารถพักได้โดยไม่ต้องคงแรงบิด

  ขั้นตอนที่ 7 — รวมลำดับใน loop()
  waitSW_20() -> moveUntilBlack() -> ทำงาน Servo เมื่อพบเส้น
  สุดท้ายเรียก stopMotors() เพื่อยืนยันว่ามอเตอร์หยุด

  ขั้นตอนที่ 8 — ทดสอบและปรับปรุง
  - ทดสอบครั้งแรกโดยยกล้อพ้นพื้น
  - ยืนยันว่าคำสั่งเดินหน้าทำให้รถเคลื่อนที่ไปข้างหน้าจริง
  - ปรับ leftSpeed/rightSpeed ให้รถวิ่งตรง
  - ตรวจสอบว่าการพบเส้นทำให้มอเตอร์หยุด
  - ทดสอบกรณีไม่พบเส้นและยืนยันว่า Timeout ทำให้หยุด
  - ตรวจสอบแหล่งจ่าย Servo และกราวด์ร่วมตามข้อกำหนดอุปกรณ์
  - ตรวจสัญญาณโดยถอด Servo ก่อน แล้วปรับเทียบช่วง 45–150 องศาโดยถอดแขน
  - หากมีเสียงคราง ไม่หมุน หรือร้อนผิดปกติ ให้ตัดไฟทันที

  แบบฝึกหัด:
  A. เปลี่ยนความเร็วซ้ายและขวาให้เหมาะกับรถของตน
  B. ปรับเวลา Timeout ให้เหมาะกับสนาม
  C. เปลี่ยนเงื่อนไขจากพบเส้นด้านใดด้านหนึ่ง เป็นต้องพบทั้งสองด้าน
  D. เพิ่มการถอยหลังหรือเลี้ยวหลังจบภารกิจ โดยใช้ API จากบท 06
  E. อธิบายว่าเหตุใดจึงต้องตรวจ calibrationReady() ก่อนสั่งมอเตอร์

  หมายเหตุ API:
  ใช้เฉพาะคำสั่งที่ประกาศใน src/ESS_Motion2350Pro.h
  lineReadLeft()/lineReadRight() อ่าน GP26/GP27 ตามลำดับ
  servoAttach()/servoWrite() ใช้ขาหมายเลข GP ของ Servo

  ---------------------------------------------------------------------
  โค้ดฉบับสมบูรณ์ — ไฟล์เดียวสำหรับภารกิจสุดท้าย
  ---------------------------------------------------------------------
*/
#include <ESS_Motion2350Pro.h>

// 1) กรอกค่าที่วัดได้จริงจากบท 05 (ช่วง 0–4095)
const int leftThreshold = -1;   // ค่า threshold เซนเซอร์ซ้าย GP26
const int rightThreshold = -1;  // ค่า threshold เซนเซอร์ขวา GP27

// true: ค่าพื้นดำต่ำกว่า threshold, false: ค่าพื้นดำสูงกว่า threshold
const bool leftBlackIsLow = true;
const bool rightBlackIsLow = true;

// 2) ค่าควบคุมรถและ Servo
const int leftSpeed = 100;                 // ความเร็วฝั่งซ้าย 0–255
const int rightSpeed = 100;                // ความเร็วฝั่งขวา 0–255
const unsigned long travelTimeoutMs = 3000UL;
const int servoPin = 7;
const int servoReadyAngle = 150;
const int servoActionAngle = 45;

// 3) ตรวจสอบว่ากรอกค่าปรับเทียบแล้วหรือยัง
bool calibrationReady() {
  return leftThreshold >= 0 && leftThreshold <= 4095 &&
         rightThreshold >= 0 && rightThreshold <= 4095;
}

// 4) แปลงค่า Analog ให้เป็นสถานะพบ/ไม่พบเส้นดำ
bool isBlack(int sensorValue, int threshold, bool blackIsLow) {
  return blackIsLow ? sensorValue <= threshold : sensorValue >= threshold;
}

// 5) เคลื่อนที่จนพบเส้นดำ หรือหมดเวลาที่กำหนด
// คืน true เมื่อพบเส้น และคืน false เมื่อไม่ได้ปรับเทียบหรือ Timeout
bool moveUntilBlack() {
  stopMotors();

  if (!calibrationReady()) {
    return false; // ยังไม่อนุญาตให้รถเคลื่อนที่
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

    delay(5);
  }

  stopMotors(); // ไม่พบเส้นภายในเวลาที่กำหนด ต้องหยุด
  return false;
}

// 6) สั่งกลไก Servo ทำภารกิจแล้วกลับตำแหน่งพร้อม
void performServoAction() {
  servoAttach(servoPin, servoReadyAngle);
  if (!servoAttached(servoPin)) {
    pinMode(servoPin, OUTPUT);
    digitalWrite(servoPin, LOW);
    return;
  }
  servoWrite(servoPin, servoReadyAngle);
  delay(700);
  servoWrite(servoPin, servoActionAngle);
  delay(500);
  servoWrite(servoPin, servoReadyAngle);
  delay(700);
  servoDetach(servoPin);
}

// 7) เตรียมอุปกรณ์ก่อนเริ่มทำงาน
void setup() {
  motionBegin();                    // เตรียมปุ่ม GP20/GP21, ADC และหยุดมอเตอร์
  setDrive2WD(M1, M2);              // กำหนด M1 ซ้าย, M2 ขวา
  pinMode(servoPin, OUTPUT);
  digitalWrite(servoPin, LOW); // ไม่ส่งพัลส์ระหว่างรอ
}

// 8) ลำดับภารกิจหลัก
void loop() {
  waitSW_20();                      // รอกดและปล่อยปุ่มเริ่ม

  if (moveUntilBlack()) {           // ทำงานต่อเมื่อพบเส้นดำเท่านั้น
    performServoAction();
  }

  stopMotors();                     // ยืนยันหยุดมอเตอร์เมื่อจบทุกครั้ง
}
