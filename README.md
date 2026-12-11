# ESS_Motion2350Pro

ไลบรารีควบคุมหุ่นยนต์สำหรับบอร์ด Cytron MOTION 2350 Pro รุ่น 0.1.0 สำหรับบทเรียน 00–10

ติดตั้งแพ็กเกจบอร์ด Raspberry Pi Pico/RP2040/RP2350 ของ Earle Philhower ใน Boards Manager แล้วเลือก Cytron Motion 2350 Pro เมื่อลงทะเบียน Arduino Library Manager สำเร็จ ให้ค้นหา ESS_Motion2350Pro กด Install และยอมรับการติดตั้ง Cytron Motor Drivers Library พร้อมกัน ระหว่างรอดัชนี Arduino ให้ติดตั้งไดรเวอร์มอเตอร์ผ่าน Library Manager แล้วใช้ Sketch → Include Library → Add .ZIP Library กับ ZIP ของรุ่นนี้

ทุกตัวอย่างใช้ header เดียว เปิดได้จาก File → Examples → ESS_Motion2350Pro

```cpp
#include <ESS_Motion2350Pro.h>

void setup() {
  motionBegin();          // เตรียมปุ่ม ADC และหยุดมอเตอร์
  setDrive2WD(M1, M2);    // รถสองล้อ ซ้ายก่อนขวา
}

void loop() {
  waitSW_20();                       // รอกดและปล่อยปุ่ม
  moveForward_time(120, 130, 1000);  // เดินหน้า 1 วินาทีแล้วหยุด
}
```

รถสี่ล้อใช้ผังเริ่มต้น M1 ซ้ายหน้า M2 ขวาหน้า M3 ซ้ายหลัง M4 ขวาหลัง\n\n### Drive Trim: คำสั่งใดนำค่าชดเชยไปใช้\n\n- `setDriveTrim(left, right)` บันทึกค่าชดเชยของฝั่งซ้ายและขวาเท่านั้น ไม่ได้สั่งให้มอเตอร์หมุน\n- คำสั่งที่รับความเร็วค่าเดียว เช่น `moveForward(speed)` และ `moveForward_time(speed, time_ms)` นำค่า Trim ไปบวกกับกำลังของแต่ละฝั่งก่อนส่งให้มอเตอร์\n- คำสั่งที่รับความเร็วซ้ายและขวาแยกกัน เช่น `moveForward(leftSpeed, rightSpeed)` และ `moveForward_time(leftSpeed, rightSpeed, time_ms)` ใช้ค่าที่กำหนดโดยตรง ไม่ใช้ Trim\n- ตัวอย่าง: ตั้ง `setDriveTrim(-5,  0)` แล้วเรียก `moveForward_time(150, 1000)` จะส่งกำลัง (145, 150) ส่วน `moveForward_time(150, 150, 1000)` จะส่งกำลัง (150, 150)\n- `motionBegin()` เตรียมปุ่ม GP20/GP21 เป็น `INPUT_PULLUP` อยู่แล้ว ตัวอย่างที่ใช้ `waitSW_20()` ไม่ต้องตั้ง `pinMode(20, INPUT_PULLUP)` ซ้ำ\n\nในบท 09–10 วัดค่าพื้นจริงแล้วแก้ threshold ของแต่ละขาก่อนเริ่มวิ่ง

- [คำสั่งที่มี implementation ในรุ่นนี้](src/ESS_Motion2350Pro.h)
- [ตัวอย่างใช้ ESS](examples) และ [ตัวอย่างต้นฉบับสำหรับฝึกเขียนฟังก์ชันเอง](lessons)
- [แผนระยะถัดไป 483/575 รูปแบบ](docs/ESS_Motion2350Pro_API_Registry.md)
- [รายงานตรวจสเก็ตช์ต้นฉบับ](docs/Lesson_Compatibility.md)

สถานะการทดลองบนฮาร์ดแวร์ของรุ่นนี้ยังรอผลจากบอร์ดจริง
