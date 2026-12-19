# รายงานตรวจความเข้ากันได้ของบทเรียน ESS_Motion2350Pro

ขอบเขตตรวจ: lessons 00–11, header สาธารณะรุ่น 0.1.2 และ implementation ใน src/
วันที่ตรวจปรับปรุง: 19 ธันวาคม 2569

## หลักการตรวจ
- บทเรียน 00–05 สอนพื้นฐาน Arduino และการสร้างความเข้าใจด้วยคำสั่งพื้นฐาน จึงไม่จำเป็นต้องเรียก API ของไลบรารีทุกบท
- บท 04 สร้าง waitSW_20() เองเพื่อสอนการเขียนฟังก์ชัน ไม่ควร include ESS_Motion2350Pro.h ในสเก็ตช์นี้ เพราะจะเกิดชื่อฟังก์ชันซ้ำ
- บท 06–11 เป็นช่วงฝึกใช้และบูรณาการ โดยต้องใช้ API ตาม header เมื่อนำความสามารถของไลบรารีมาใช้
- ตรวจชื่อฟังก์ชันและชนิดพารามิเตอร์กับ src/ESS_Motion2350Pro.h; การตรวจซอร์สไม่ทดแทนการ Compile และทดสอบฮาร์ดแวร์

## ตารางบทเรียน

| บท | เป้าหมาย | รูปแบบการใช้ไลบรารี / API | ผลตรวจเอกสาร |
|---|---|---|---|
| 00 Verify | โครงสร้าง setup/loop | ไม่ใช้ API | ผ่านตามวัตถุประสงค์ |
| 01 Blink | Digital Output | ไม่ใช้ API | ผ่านตามวัตถุประสงค์ |
| 01 Blink Variables | ตัวแปรและชื่อขา | ไม่ใช้ API | ผ่านตามวัตถุประสงค์ |
| 02 Motor Test | ทดสอบมอเตอร์ด้วย Cytron driver โดยตรง | Cytron Motor Drivers Library เพื่อสอนระดับล่าง | ต้องยืนยันทิศมอเตอร์บนบอร์ดจริง |
| 03 Button Direct | อ่านปุ่มโดยตรง | ไม่ใช้ API | ผ่านตามวัตถุประสงค์ |
| 03 Button Variables | ใช้ตัวแปรแทนขา | ไม่ใช้ API | ผ่านตามวัตถุประสงค์ |
| 04 Function Wait | สร้างฟังก์ชันรอปุ่มด้วยตนเอง | สร้าง waitSW_20() ในสเก็ตช์ | ห้าม include ไลบรารีที่มีชื่อฟังก์ชันซ้ำ |
| 05 Analog | อ่าน ADC และเก็บค่า Calibration | analogRead(), analogReadResolution(12) | เพิ่มขั้นตอนวัดพื้นขาว/ดำและส่งค่าต่อบท 09–11 |
| 06 Movement | เดินหน้า ถอยหลัง เลี้ยว และ Drive Trim | ตัวอย่างระดับล่าง; ต้องเทียบกับตัวอย่าง ESS ใน examples | ต้องตรวจความสอดคล้องก่อนสอนใช้ API |
| 07 Servo | ควบคุม Servo | Servo.h เพื่อสอนพื้นฐาน | ต้องตรวจ dependency กับ Arduino-Pico Core |
| 08 Integrate | รวมมอเตอร์ ปุ่ม และ Servo | ตัวอย่างพื้นฐานระดับล่าง | ต้องเทียบกับ examples |
| 09 Stop Black Line | อ่านเซนเซอร์และหยุดที่เส้นดำ | ตัวอย่างระดับล่าง; examples เป็นจุดเทียบ ESS API | ต้อง Compile ทั้งคู่และทดสอบจริง |
| 10 Final Mission | เคลื่อนที่จนพบเส้นดำ | motionBegin, setDrive2WD, waitSW_20, lineReadLeft, lineReadRight, drive, stopMotors | ใช้ API ที่ประกาศใน header |
| 11 Final Integrated Project | รวมปุ่ม มอเตอร์ เซนเซอร์ และ Servo | motionBegin, setDrive2WD, waitSW_20, lineReadLeft, lineReadRight, drive, stopMotors, servoAttach, servoAttached, servoWrite, servoDetach | ใช้ API ที่ประกาศใน header; มี Calibration guard และ Timeout |

## ตรวจ API ของบท 10–11 กับ Header

| API | Declaration ใน header | การใช้งาน |
|---|---|---|
| motionBegin | void motionBegin() | เริ่มระบบ |
| setDrive2WD | void setDrive2WD(MotorChannel left, MotorChannel right) | กำหนด M1 ซ้าย M2 ขวา |
| waitSW_20 | void waitSW_20() | รอกดและปล่อย GP20 |
| lineReadLeft | int lineReadLeft() | อ่าน GP26 |
| lineReadRight | int lineReadRight() | อ่าน GP27 |
| drive | void drive(int leftPower, int rightPower) | สั่งกำลังซ้าย/ขวา |
| stopMotors | void stopMotors() | หยุดชุดขับ |
| servoAttach | void servoAttach(int pin), void servoAttach(int pin, int initialAngle) | เริ่ม Servo และกำหนดพัลส์แรกได้ |
| servoAttached | bool servoAttached(int pin) | ตรวจการ Attach |
| servoDetach | void servoDetach(int pin) | หยุดพัลส์และตั้ง LOW หลัง Attach |
| servoWrite | void servoWrite(int pin, int angle) | สั่งมุม Servo |

## ประเด็นที่ต้องทดสอบ
1. Compile บทเรียนทุกไฟล์ด้วย FQBN rp2040:rp2040:cytron_motion_2350_pro
2. ยืนยันว่าไลบรารี Servo ที่มากับ Arduino-Pico Core ใช้ได้กับบอร์ดและเวอร์ชัน Core ที่ CI ติดตั้ง
3. ทดสอบผัง M1 ซ้าย / M2 ขวา และทิศทางบวก/ลบบนบอร์ดจริง
4. ทดสอบการหยุดมอเตอร์เมื่อพบเส้นและเมื่อ Timeout
5. ทดสอบ GP7 โดยไม่เสียบ Servo ก่อน; ตรวจช่วง 150→45→150 และ LOW หลัง Detach จากนั้นทดสอบไฟเลี้ยงและกลไกโดยถอดแขนก่อน
6. วัดค่าเซนเซอร์บนพื้นจริงและยืนยัน threshold กับขั้วสัญญาณแยกซ้าย/ขวา

## สถานะรับรอง
ผล GitHub Actions สำหรับ Candidate `7c6bdde40016a8e4f5aff27c5f997b67c362e7ad`: Compile ทุก examples/lessons 29/29 และ Servo regression 6/6 ผ่าน ผู้ใช้งานยืนยันผลทดสอบ MG90S GP7, เสียง GP22 และตัวอย่าง Servo ร่วมกับเสียงเมื่อ 19 ธันวาคม 2026; การทดสอบมอเตอร์และเซนเซอร์บนฮาร์ดแวร์จริงทุกบทไม่ได้รับการยืนยันเพิ่มเติม

## เพิ่มเติม v0.1.3
- examples/09 ใช้ API moveUntilBlack ที่รองรับ Trim; lessons/09 คงตัวอย่างระดับล่าง
- examples/10 และ lessons/10 เปลี่ยนชื่อ helper เป็น moveUntilBlackLocal เพื่อไม่ชน API ใหม่; lessons/11 คง helper แบบไม่มีพารามิเตอร์
- [คู่มือ Black Line & Drive Trim](Black_Line_Trim.md); ผู้ใช้งานยืนยันผลตรวจรับบนบอร์ดจริงครบ 16/16 รายการ เมื่อ 19 ธันวาคม 2026 ([บันทึกผล](https://github.com/naruttre-hub/ESS_Motion2350Pro/pull/19#issuecomment-7868150806)); ZIP ที่ส่งทดสอบอ้างอิง `0f1f4a2745d4b19f20ba4e9fd88cc9bcab62bb9f` (ไม่ได้ตรวจ hash ของไฟล์ติดตั้งจริงแยกต่างหาก)

- [Arduino Compile และ Black Line/Servo regression](https://github.com/naruttre-hub/ESS_Motion2350Pro/actions/runs/50491735552) และ [Sound/Servo regression](https://github.com/naruttre-hub/ESS_Motion2350Pro/actions/runs/50491735527) ผ่านทั้งสอง Workflow บน `0f1f4a2745d4b19f20ba4e9fd88cc9bcab62bb9f`
