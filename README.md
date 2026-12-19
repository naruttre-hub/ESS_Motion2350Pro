# ESS_Motion2350Pro

ไลบรารีควบคุมหุ่นยนต์สำหรับบอร์ด Cytron MOTION 2350 Pro รุ่น 0.1.3 ใช้เป็นฐานสำหรับบทเรียน 00–11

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

### เดินหน้าจนพบเส้นดำ (Black-line Trim)

`moveUntilBlack(leftSpeed, rightSpeed)` เป็นข้อยกเว้นเฉพาะคำสั่งใหม่: ใช้ Trim แยกฝั่งแม้รับความเร็วสองค่า ส่วน `moveForward(leftSpeed, rightSpeed)` และคำสั่งเดิมยังไม่ใช้ Trim ตามมาตรฐานเดิม

- เรียก `motionBegin()` ก่อนใช้งาน (ADC 12 บิต GP26/GP27)
- `lineSetThreshold(left, right)` ตั้งเกณฑ์ 0–4095; ค่าไม่ถูกต้องจะยกเลิกการปรับเทียบ
- `lineSetBlackHigh(false)` ใช้เมื่อพื้นดำมีค่าต่ำกว่า (ค่าเริ่มต้น); true เมื่อพื้นดำมีค่าสูงกว่า
- `moveUntilBlack(100, 100)` หยุดเมื่อพบสีดำด้านใดด้านหนึ่ง หรือครบ 3000 ms; คืน true เมื่อพบเส้น
- `moveUntilBlack(100, 100, 5000)` กำหนด timeout เองเป็น ms; ค่า 0 ไม่อนุญาตให้วิ่ง
- `setDriveTrim(-10, 5)` ให้กำลัง 90/105 เมื่อสั่ง 100/100; จำกัด 0–255 และไม่เพิ่มกำลังให้ฝั่งที่สั่ง 0 หรือต่ำกว่า
- หาก Sketch เดิมมีฟังก์ชันชื่อเดียวกันและพารามิเตอร์สองตัว ให้ลบหรือเปลี่ยนชื่อฟังก์ชันเดิมก่อนใช้ API ใหม่
- ดู examples/09_Stop_Black_Line; lessons/09_Stop_Black_Line ยังคงเป็นแบบฝึกเขียนโดยตรง
- ทดสอบ mock: `g++ -std=c++11 -Wall -Wextra -Itests/black_line_stubs -Itests/servo_hotfix_stubs -Isrc tests/check_black_line_trim.cpp src/Drive.cpp src/BlackLine.cpp -o /tmp/black_line_test && /tmp/black_line_test`

คู่มือและโค้ดตัวอย่าง: [09 Stop Black Line — Drive Trim](docs/Black_Line_Trim.md). ผู้ใช้งานยืนยันผลตรวจรับบนบอร์ดจริงครบ 16/16 รายการ เมื่อ 19 ธันวาคม 2026 ([บันทึกผล](https://github.com/naruttre-hub/ESS_Motion2350Pro/pull/19#issuecomment-7868150806)); ZIP ที่ส่งทดสอบอ้างอิง `0f1f4a2745d4b19f20ba4e9fd88cc9bcab62bb9f` (ไม่ได้ตรวจ hash ของไฟล์ติดตั้งจริงแยกต่างหาก)

## Servo — การตีลูกบาศก์ (MG90S, GP7)

รุ่น 0.1.2 ปรับ examples 07, 08, 10 และ lessons 07, 08, 11 ให้ส่งพัลส์เฉพาะขณะทำภารกิจ: รอกดปุ่ม GP20 โดย GP7 เป็น LOW → Attach ที่ 150° → รอ 700 ms → 45° รอ 500 ms → กลับ 150° รอ 700 ms → Detach และ GP7 เป็น LOW

- `servoAttach(pin, initialAngle)` กำหนดพัลส์แรกโดยตรง (1000–2000 µs, 0–180°); ตรวจ `servoAttached(pin)` ก่อนใช้งาน
- `servoAttach(pin)` และ `servoWrite(pin, angle)` ยังคงใช้ได้เช่นเดิมสำหรับงานที่ต้อง Hold; ไม่ Detach อัตโนมัติสำหรับทุกงาน
- `servoDetach(pin)` หยุดพัลส์และตั้ง GPIO เป็น LOW เมื่อเคย Attach แล้ว การ Detach ไม่ใช่การตัดไฟ Servo
- มุม 45–150° เป็นค่าของกลไกตัวอย่าง ไม่ใช่ช่วงปลอดภัยสำหรับ Servo ทุกตัว ตรวจไฟเลี้ยงและปรับเทียบโดยถอดแขนก่อน หยุดทันทีหากร้อนผิดปกติ ไม่หมุน หรือมีเสียงคราง
- ผู้ใช้งานยืนยันผลทดสอบ Servo Hotfix บน MG90S/GP7 บนบอร์ดจริงแล้ว แต่ยังไม่ยืนยันต้นเหตุที่ Servo เสียหรือประสิทธิภาพการป้องกันแรงดันกระชาก กระแสเกิน หรือความร้อน

## Sound & Buzzer (GP22)

รุ่น 0.1.2 เพิ่มหมวดเสียง 18 รูปแบบจาก v0.2.0 โดยไม่เปลี่ยน Source Code ของ Servo Hotfix, Motor, Button หรือ Analog เพิ่มเติมจาก Candidate ที่ทดสอบผ่านแล้ว

```cpp
#include <ESS_Motion2350Pro.h>

void setup() {
  motionBegin();
  soundStart();
}
void loop() {
  waitSW_20();
  soundOK();
}
```

- `beep()` หรือ `beep(1000, 200)` เล่นเสียงแล้วหยุด; `soundStart()`, `soundFinish()`, `soundWarning()`, `soundError()`, `soundClick()`, `soundOK()` เป็นเสียงสำเร็จรูป
- `buzzerTone(hz)` ส่งเสียงต่อเนื่องจนสั่ง `buzzerOff()`; คำสั่งเสียงแบบมีระยะเวลาเป็น blocking
- ทดสอบเสียงโดยเปิดสวิตช์ Buzzer บนบอร์ด ใช้ตัวอย่าง [16_Sound_Buzzer](examples/16_Sound_Buzzer) โดยถอด Servo ออกก่อน
- ตัวอย่างเสริม [07_Servo_With_Sound](examples/07_Servo_With_Sound) เล่นเสียงก่อน Attach และหลัง Detach เท่านั้น ไม่เปลี่ยนระยะเวลาทำงาน Servo 700/500/700 ms
- ผู้ใช้งานยืนยันผลทดสอบเสียงและตัวอย่าง Servo ร่วมกับเสียงแบบแยกช่วงแล้ว; ยังไม่ได้รับรองการส่งเสียงพร้อมกับพัลส์ Servo หรือมอเตอร์ที่กำลังหมุน และไม่รับประกันความปลอดภัยทางไฟฟ้า
- [คู่มือคำสั่งเสียงทั้ง 18 รูปแบบ](docs/Sound_Buzzer.md)

## สถานะ API

- [Header ที่ประกาศ API ของรุ่น 0.1.3](src/ESS_Motion2350Pro.h)
- [ตัวอย่างใช้ ESS](examples) และ [ตัวอย่างต้นฉบับสำหรับฝึกเขียนฟังก์ชันเอง](lessons) (บท 00–11; บท 11 เป็นโครงงานบูรณาการฉบับสมบูรณ์)
- [ทะเบียน API และแผน 483/575 รูปแบบ](docs/ESS_Motion2350Pro_API_Registry.md)
- [รายงานตรวจความเข้ากันได้ของบทเรียน](docs/Lesson_Compatibility.md)

ทะเบียน API เป็นแผนการออกแบบสำหรับรุ่นถัดไป ไม่ได้หมายความว่าทุกรูปแบบมี implementation ในรุ่น 0.1.3 แล้ว ให้ยึด declaration ใน header และซอร์สที่เผยแพร่เป็นรายการคำสั่งที่ใช้งานได้จริง

## ผลตรวจรับ v0.1.2

- ผู้ใช้งานยืนยัน Servo Hotfix, Buzzer GP22 และ Servo ร่วมกับเสียงบนบอร์ดจริง (19 ธันวาคม 2026)
- Candidate ที่ทดสอบ: `7c6bdde40016a8e4f5aff27c5f997b67c362e7ad`
- [Compile ตัวอย่างและบทเรียน 29/29 และ Servo mock 6/6](https://github.com/naruttre-hub/ESS_Motion2350Pro/actions/runs/50481159196)
- [ทดสอบตรรกะเสียงและลำดับ Servo ร่วมกับเสียง](https://github.com/naruttre-hub/ESS_Motion2350Pro/actions/runs/50481159245)
- ยังไม่ได้ทดสอบฮาร์ดแวร์ทุกระบบและทุกกลไกพร้อมกัน; รุ่นนี้ไม่ใช่ระบบตัดไฟหรือป้องกัน Stall/กระแสเกิน

## ผลตรวจรับ v0.1.3

- ผู้ใช้งานยืนยันผลตรวจรับบนบอร์ดจริงครบ 16/16 รายการ เมื่อ 19 ธันวาคม 2026 ([บันทึกผล](https://github.com/naruttre-hub/ESS_Motion2350Pro/pull/19#issuecomment-7868150806)); ZIP ที่ส่งทดสอบอ้างอิง `0f1f4a2745d4b19f20ba4e9fd88cc9bcab62bb9f` (ไม่ได้ตรวจ hash ของไฟล์ติดตั้งจริงแยกต่างหาก)
- [Arduino Compile และ Black Line/Servo regression](https://github.com/naruttre-hub/ESS_Motion2350Pro/actions/runs/50491735552) และ [Sound/Servo regression](https://github.com/naruttre-hub/ESS_Motion2350Pro/actions/runs/50491735527) ผ่านทั้งสอง Workflow บน `0f1f4a2745d4b19f20ba4e9fd88cc9bcab62bb9f`
- การตรวจรับครอบคลุมรายการที่กำหนด ไม่ใช่การรับรองความปลอดภัยทางไฟฟ้าทุกกรณี
- [Release notes](docs/Release_v0.1.3.md) · [แผนส่งต่อ v0.2.0](docs/v0.2.0_Black_Line_Integration_Plan.md)
