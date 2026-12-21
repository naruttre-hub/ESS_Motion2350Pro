# ESS_Motion2350Pro

ไลบรารีควบคุมหุ่นยนต์สำหรับบอร์ด Cytron MOTION 2350 Pro รุ่นทดสอบ 0.2.0-alpha.2 (Phase E2) พัฒนาต่อจากฐานบทเรียน 00–11 โดยรักษาความเข้ากันได้กับ v0.1.3

## การติดตั้ง

1. ติดตั้งแพ็กเกจบอร์ด Raspberry Pi Pico/RP2040/RP2350 ของ Earle Philhower ใน Boards Manager
2. เลือกบอร์ด Cytron MOTION 2350 Pro
3. ติดตั้ง ESS_Motion2350Pro ผ่าน Arduino Library Manager และยอมรับการติดตั้ง Cytron Motor Drivers Library ซึ่งเป็น dependency
4. เปิดตัวอย่างได้จาก File → Examples → ESS_Motion2350Pro

ระหว่างรอการเผยแพร่หรืออัปเดตดัชนี Arduino สามารถติดตั้ง Cytron Motor Drivers Library ผ่าน Library Manager และติดตั้ง ZIP ของไลบรารีนี้ผ่าน Sketch → Include Library → Add .ZIP Library ได้

## ตัวอย่างเริ่มต้น

ทุกตัวอย่างใช้ header สาธารณะเพียงไฟล์เดียว

```cpp
#include <ESS_Motion2350Pro.h>

void setup() {
  motionBegin();          // เตรียมปุ่ม GP20/GP21, ADC และหยุดมอเตอร์
  setDrive2WD(M1, M2);    // รถสองล้อ: ซ้ายก่อนขวา
}

void loop() {
  waitSW_20();                       // รอกดและปล่อยปุ่ม GP20
  moveForward_time(120, 130, 1000);  // เดินหน้า 1 วินาทีแล้วหยุด
}
```

รถสี่ล้อใช้ผังเริ่มต้น M1 ซ้ายหน้า, M2 ขวาหน้า, M3 ซ้ายหลัง และ M4 ขวาหลัง

## Drive Trim

- `setDriveTrim(left, right)` บันทึกค่าชดเชยของฝั่งซ้ายและขวาเท่านั้น ไม่ได้สั่งให้มอเตอร์หมุน
- คำสั่งที่รับความเร็วค่าเดียว เช่น `moveForward(speed)` และ `moveForward_time(speed, time_ms)` นำค่า Trim ไปบวกกับกำลังของแต่ละฝั่งก่อนส่งให้มอเตอร์
- คำสั่งที่รับความเร็วซ้ายและขวาแยกกัน เช่น `moveForward(leftSpeed, rightSpeed)` และ `moveForward_time(leftSpeed, rightSpeed, time_ms)` ใช้ค่าที่กำหนดโดยตรง ไม่ใช้ Trim
- ตัวอย่าง: ตั้ง `setDriveTrim(-5, 0)` แล้วเรียก `moveForward_time(150, 1000)` จะส่งกำลัง (145, 150) ส่วน `moveForward_time(150, 150, 1000)` จะส่งกำลัง (150, 150)
- `motionBegin()` ตั้ง GP20/GP21 เป็น `INPUT_PULLUP` อยู่แล้ว ตัวอย่างที่ใช้ `waitSW_20()` หรืออ่านปุ่ม GP20/GP21 โดยตรงไม่ต้องตั้ง `pinMode(..., INPUT_PULLUP)` ซ้ำ

ในบท 05 ให้วัดค่าพื้นขาว/ดำของ GP26 และ GP27 เพื่อกำหนด threshold แยกซ้าย/ขวา ก่อนนำไปใช้ในบท 09–11 โดยบท 10–11 จะไม่เริ่มขับเคลื่อนหาก threshold ยังเป็น -1.

## สถานะ API

- [Header ที่ประกาศ API ของชุดพัฒนา](src/ESS_Motion2350Pro.h)
- [ตัวอย่างใช้ ESS](examples) และ [ตัวอย่างต้นฉบับสำหรับฝึกเขียนฟังก์ชันเอง](lessons) (บท 00–11; บท 11 เป็นโครงงานบูรณาการฉบับสมบูรณ์)
- [ทะเบียน API และแผน 483/575 รูปแบบ](docs/ESS_Motion2350Pro_API_Registry.md)
- [รายงานตรวจความเข้ากันได้ของบทเรียน](docs/Lesson_Compatibility.md)

ทะเบียน API ครอบคลุมทั้งคำสั่งรุ่นปัจจุบันและแผนรุ่นถัดไป ให้ยึด declaration ใน header และซอร์สที่เผยแพร่เป็นรายการคำสั่งที่ใช้งานได้จริง

สถานะการทดสอบฮาร์ดแวร์ของรุ่นนี้ยังรอผลยืนยันจากบอร์ดจริง

## Development — v0.2.0

ชุดพัฒนาหมวดเวลาและตัวจับเวลา: [Timing API และข้อกำหนดทดสอบ](docs/v0.2.0_Timing.md) (ยังไม่ใช่ Release)

## Integration branch — v0.2.0

Branch นี้รวม Source Code ของ Batch 1–15 เพื่อทดสอบเท่านั้น รุ่นทดสอบ 0.2.0-alpha.2 ยังไม่ใช่ Stable Release และไม่แทนที่ v0.1.3

ติดตั้ง Adafruit NeoPixel เพิ่มสำหรับการ Compile ชุดพัฒนา หลีกเลี่ยงการใช้หลายโมดูลบน GPIO เดียวกัน

ดู [Phase A integration record](docs/v0.2.0_Integration_Phase_A.md) สำหรับสถานะและข้อจำกัด

## Phase E2 — Active Brake (รุ่นทดสอบ)

- บอร์ด MOTION 2350 Pro: `motorBrake()`, `motorBrakeAll()`, `brakeMotors()`, `motionBrake()` และ `mecanumBrake()` ใช้เส้นทาง Active Brake ที่กำหนด GPIO ของมอเตอร์ทั้งคู่เป็น HIGH หลังยกเลิก PWM และเป้าหมาย Ramp
- `motorStop()` และ `stopMotors()` ยังเป็นคำสั่งหยุดแบบเดิม เมื่อไม่ได้อยู่ในภาวะ Safety Brake ที่ล็อกไว้
- Safety Motor Mode 1 สั่งเบรกทั้งสี่มอเตอร์เมื่อเกิด Fault; การเรียก Stop ซ้ำในภาวะดังกล่าวไม่ปลดเบรกโดยไม่ตั้งใจ
- Backend อื่นยังใช้การหยุดแบบเดิม ไม่รับประกัน Active Brake
- ทดสอบเส้นทางโค้ดบอร์ดด้วย GPIO Stub ใน `tests/check_active_brake.cpp` และ GitHub Actions; ไม่ใช่หลักฐานการวัดสัญญาณหรือแรงเบรกบนบอร์ดจริง
- ข้อความสถานะ provisional brake ในเอกสาร Batch รุ่นก่อนเป็นประวัติการพัฒนา สำหรับ Phase E2 ให้ยึดรายละเอียดข้างต้น
- Watchdog ยังเป็น Software Watchdog แบบ cooperative; Hardware Watchdog เป็น Phase E3

### รายการทดสอบกับบอร์ดจริง

ดำเนินการทีละรายการโดยผู้ควบคุมที่สามารถตัดไฟได้ทันที ยกล้อพ้นพื้น ใช้มอเตอร์ที่เหมาะกับแรงดันและเริ่มด้วยกำลังต่ำ หยุดหากมีความร้อนผิดปกติ กลิ่น หรือกระแสผิดปกติ

1. ตรวจสอบบทเรียนเดิมจาก v0.1.3: ปุ่ม GP20, มอเตอร์ M1/M2, Drive Trim
2. ทดสอบ Servo GP7 เริ่ม 150 องศาและระบบเสียงแยกกัน ก่อนทดสอบพร้อมกัน
3. ทดสอบ `moveUntilBlack()` ด้วย threshold ที่วัดจริงและเวลาหมดกำหนด
4. เปรียบเทียบ Stop และ Brake ขณะล้อหมุนช้า ตรวจสอบว่าคำสั่งขับเคลื่อนใหม่ทำงานตามที่กำหนด
5. ทดสอบ Emergency Stop และ Command Timeout โดยไม่ให้บุคคลหรือสิ่งของอยู่ในแนวเคลื่อนที่ ตรวจสอบว่าไม่กลับมาหมุนเองหลัง Reset Fault
6. ทดสอบ 4WD/Mecanum เฉพาะเมื่อมีชุดฮาร์ดแวร์ที่เหมาะสม

บันทึกผลแต่ละข้อและหมายเลขรุ่นทดสอบ ไม่ควรนำรุ่น alpha ไปใช้แทน v0.1.3 ในชั้นเรียนจนกว่าจะตรวจสอบฮาร์ดแวร์ที่เกี่ยวข้องแล้ว
