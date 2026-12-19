# ESS_Motion2350Pro · ทะเบียน API สำหรับตรวจออกแบบ

2 ธันวาคม 2569 · Phase 0 ฉบับรายคำสั่ง · 15 หมวด · 578 รูปแบบ · 561 ชื่อ

อ่านคู่กับ ESS_Motion2350Pro_Phase0.md ซึ่งเก็บข้อตกลงการติดตั้งและผังรถ ทะเบียนนี้เป็นข้อเสนอสำหรับเขียน header ไม่ใช่รุ่นติดตั้งจริง “สเปกเดิม” หมายถึง 7 แถวที่มีอยู่ในฉบับแรก ส่วนแถว “ร่าง” รวมทั้งชื่อเดิมจากบทเรียนที่เพิ่งกำหนดชนิดพารามิเตอร์ในครั้งนี้ ชื่อ ชนิด และรายละเอียดใหม่ยังต้องเทียบกับรายการเดิมก่อนตรึง API

## วิธีอ่านและตรวจรับ

- หน่วย ms, time_ms, onMs, offMs, stepMs เป็นมิลลิวินาที ส่วน us, minUs, maxUs, neutralUs เป็นไมโครวินาที Hz เป็นรอบต่อวินาที และ angle เป็นองศา แต่ละแถวมี ID คงที่สำหรับผูกกับตัวอย่างและผลทดสอบ
- “รอ” หมายถึงคำสั่งดำเนินจนจบกิจกรรมหรือถึง timeout แล้วคืน “หนึ่งครั้ง” หมายถึงตั้งค่า อ่านค่า หรือประมวลผลหนึ่งธุรกรรม ซึ่งอาจใช้เวลาสื่อสารกับอุปกรณ์ อ่านหลายตัวอย่าง หรือเขียนบัฟเฟอร์ คำสั่ง Update/Step ต้องได้รับการเรียกซ้ำเมื่อใช้โหมดทำงานต่อเนื่อง
- โครงสร้างติดตั้งใช้ Library Manager, header สาธารณะ ESS_Motion2350Pro.h ไฟล์เดียว มอเตอร์ใช้ Cytron Motor Drivers Library และเซอร์โวใช้ Servo ของแพ็กเกจบอร์ดตามสเปกแรก ต้องตรวจ dependency ใหม่ของ RGB และส่วนขยายตามรุ่นที่ทดสอบ
- ค่าเริ่มต้นที่ยืนยันคือ 4WD ตาม M1 ซ้ายหน้า M2 ขวาหน้า M3 ซ้ายหลัง M4 ขวาหลัง, motor limit 255, ramp 0 ms, debounce 20 ms, RGB 25%, เสียง 1000 Hz/100 ms, ADC 12 บิต, servo 1000–2000 µs, ปุ่มหยุดฉุกเฉินปิด, เซอร์โว HOLD และ log 32 รายการ
- ข้อเสนอสำหรับขอบเขตผิดปกติของ Drive เมื่อเวลา ≤0 ให้หยุดเฉพาะชุดขับทันที เมื่อผังซ้ำหรือมีช่องไม่ถูกต้อง ให้คงผังเดิมและบันทึกรหัสผิดพลาด เมื่อเปลี่ยนผังที่ถูกต้องขณะรถวิ่งให้หยุดช่องในผังเดิมก่อนเปลี่ยน ข้อเสนอนี้ต้องทดสอบด้วยกรณี 2WD ที่ M3 เป็นกลไกแยก
- **มาตรฐาน Drive Trim (แนวทาง A):** `setDriveTrim(left,right)` บันทึกค่าชดเชยเท่านั้น ไม่สั่งมอเตอร์ทำงาน; overload ที่รับความเร็วค่าเดียวจะใช้ Trim; overload ที่รับความเร็วซ้าย/ขวาแยกกันจะไม่ใช้ Trim และส่งค่าที่กำหนดโดยตรง; ห้ามชดเชยซ้ำ; กำลังหลังชดเชยถูกจำกัดในช่วง 0–255 สำหรับคำสั่งเดินหน้า/ทิศทางที่ใช้ `forwardPower()`; คำสั่งกำลัง ≤0 คืนค่า 0 ก่อนคิด Trim
- เมื่อรอปุ่มหรือสั่งขับตามเวลา การทดสอบต้องรวมกดฉุกเฉินระหว่างรอและตรวจเวลาตอบสนองจริง ผลทดสอบวงจรมอเตอร์/stop/brake และสมรรถนะบนรถยังเปิดอยู่
- เลือกเงื่อนไขพบเส้นในบทเรียนตอนเขียนโค้ดตามที่ครูกำหนด คำสั่งทั้ง any/both อ่านสถานะอย่างเดียว

## ยอดรายหมวด

| หมวด | งาน | รูปแบบ | เริ่มใช้ในรุ่นที่เสนอ |
|---|---|---:|---|
| 01 | เวลาและระบบ | 8 | 0.2.0 |
| 02 | ปุ่มกด | 13 | 0.2.0 |
| 03 | เอาต์พุตดิจิทัล | 14 | 0.2.0 |
| 04 | ไฟ RGB | 15 | 0.2.0 |
| 05 | เสียง | 18 | 0.2.0 |
| 06 | มอเตอร์รายช่อง | 22 | 0.2.0 |
| 07 | ระบบขับเคลื่อน | 28 | 0.2.0 |
| 08 | ชดเชยและปรับเทียบมอเตอร์ | 37 | 0.2.0 |
| 09 | เซอร์โว | 34 | 0.2.0 |
| 10 | อินพุตดิจิทัล | 30 | 0.2.0 |
| 11 | อนาล็อกและเซนเซอร์เส้น | 60 | 0.2.0 |
| 12 | สื่อสารและ Debug | 54 | 0.2.0 |
| 13 | แรงดัน VIN และแบตเตอรี่ | 38 | 0.2.0 |
| 14 | การเคลื่อนที่และความปลอดภัย | 47 | 0.2.0 |
| 15A | ติดตามเส้น | 16 | 0.2.0 |
| 15B | PID | 18 | 0.2.0 |
| 15C | อัลตราโซนิก | 12 | 0.2.0 |
| 15D | ล้อ Mecanum | 22 | 0.2.0 |
| 15E | Encoder | 24 | 0.3.0 |
| 15F | IMU | 14 | 0.3.0 |
| 15G | USB Gamepad | 20 | 0.3.0 |
| 15H | OLED | 18 | 0.3.0 |
| 15I | ADC และ GPIO Expander | 16 | 0.3.0 |

v0.2.0 รวม 486 รุ่นถัดไปเพิ่ม 92 รวมเป็น 578 รูปแบบ

## 01 · เวลาและระบบ

| ID | รูปแบบเรียก | ผลที่คาดเมื่อทดสอบ | การทำงาน | ที่มา |
|---|---|---|---|---|
| 01-01 | `void motionBegin()` | เตรียมสถานะเริ่มต้นและหยุดชุดขับ เรียกซ้ำได้ | หนึ่งครั้ง | ร่าง |
| 01-02 | `const char* motionVersion()` | คืนข้อความรุ่นของไลบรารี | หนึ่งครั้ง | ร่าง |
| 01-03 | `void wait(uint32_t ms)` | รอตามเวลามิลลิวินาที | รอ | ร่าง |
| 01-04 | `void wait_us(uint32_t us)` | รอตามเวลาไมโครวินาที | รอ | ร่าง |
| 01-05 | `void timerStart(int slot)` | เริ่มนับเวลาใหม่ให้ช่องที่เลือก | หนึ่งครั้ง | ร่าง |
| 01-06 | `uint32_t timerRead(int slot)` | คืนมิลลิวินาทีตั้งแต่เริ่ม | หนึ่งครั้ง | ร่าง |
| 01-07 | `void timerReset(int slot)` | ตั้งจุดเริ่มเป็นเวลาปัจจุบัน | หนึ่งครั้ง | ร่าง |
| 01-08 | `bool timerElapsed(int slot, uint32_t ms)` | จริงเมื่อเวลาสะสมถึงค่าที่กำหนด | หนึ่งครั้ง | ร่าง |

## 02 · ปุ่มกด

| ID | รูปแบบเรียก | ผลที่คาดเมื่อทดสอบ | การทำงาน | ที่มา |
|---|---|---|---|---|
| SW-01 | `void waitSW_20()` | รอกด GP20 แล้วปล่อยนิ่ง | รอ | สเปกเดิม |
| SW-02 | `void waitSW_21()` | รอกด GP21 แล้วปล่อยนิ่ง | รอ | ร่าง |
| SW-03 | `int readSW(int pin)` | อ่านระดับดิบ LOW/HIGH | หนึ่งครั้ง | ร่าง |
| SW-04 | `bool isSWPressed(int pin)` | จริงเมื่อกดนิ่ง | หนึ่งครั้ง | ร่าง |
| SW-05 | `bool isSWReleased(int pin)` | จริงเมื่อปล่อยนิ่ง | หนึ่งครั้ง | ร่าง |
| SW-06 | `void waitSW(int pin)` | รอครบหนึ่งรอบกดและปล่อย | รอ | ร่าง |
| SW-07 | `void waitSWPress(int pin)` | รอจนกดนิ่ง | รอ | ร่าง |
| SW-08 | `void waitSWRelease(int pin)` | รอจนปล่อยนิ่ง | รอ | ร่าง |
| SW-09 | `int waitAnySW()` | รอปุ่มใดปุ่มหนึ่งกดและปล่อย คืนหมายเลข GP | รอ | ร่าง |
| SW-10 | `bool waitSWTimeout(int pin, uint32_t ms)` | รอทั้งรอบภายในกำหนด คืนเท็จเมื่อหมดเวลา | รอ | ร่าง |
| SW-11 | `void setSWDebounce(uint32_t ms)` | ตั้งเวลายืนยันสถานะทั้งกดและปล่อย | หนึ่งครั้ง | ร่าง |
| SW-12 | `bool isSWClicked(int pin)` | คืนจริงครั้งเดียวต่อรอบกดแล้วปล่อย | หนึ่งครั้ง | ร่าง |
| SW-13 | `bool isSWLongPressed(int pin, uint32_t ms)` | จริงเมื่อกดต่อเนื่องครบเวลาที่กำหนด | หนึ่งครั้ง | ร่าง |

## 03 · เอาต์พุตดิจิทัล

| ID | รูปแบบเรียก | ผลที่คาดเมื่อทดสอบ | การทำงาน | ที่มา |
|---|---|---|---|---|
| 03-01 | `void ledOn(int pin)` | เปิด LED ที่ขา | หนึ่งครั้ง | ร่าง |
| 03-02 | `void ledOff(int pin)` | ปิด LED ที่ขา | หนึ่งครั้ง | ร่าง |
| 03-03 | `void ledToggle(int pin)` | สลับสถานะหนึ่งครั้ง | หนึ่งครั้ง | ร่าง |
| 03-04 | `void ledBlink(int pin, uint32_t ms)` | กระพริบหนึ่งรอบ ช่วงเปิดและปิดเท่ากัน | รอ | ร่าง |
| 03-05 | `void ledBlink(int pin, uint32_t onMs, uint32_t offMs, int count)` | กระพริบตามจำนวนรอบแล้วปิด | รอ | ร่าง |
| 03-06 | `void ledWrite(int pin, bool on)` | กำหนดสถานะตาม on | หนึ่งครั้ง | ร่าง |
| 03-07 | `bool ledState(int pin)` | คืนสถานะที่สั่งล่าสุด | หนึ่งครั้ง | ร่าง |
| 03-08 | `void ledPulse(int pin, uint32_t ms)` | เปิดตามเวลาแล้วปิด | รอ | ร่าง |
| 03-09 | `void ledBlinkStart(int pin, uint32_t onMs, uint32_t offMs)` | เริ่มกระพริบเป็นคาบ | หนึ่งครั้ง | ร่าง |
| 03-10 | `void ledBlinkStop(int pin)` | จบการกระพริบและปิด | หนึ่งครั้ง | ร่าง |
| 03-11 | `bool ledBlinkActive(int pin)` | รายงานว่ามีงานกระพริบ | หนึ่งครั้ง | ร่าง |
| 03-12 | `void ledUpdate()` | อัปเดต LED ที่กำลังกระพริบ | หนึ่งครั้ง | ร่าง |
| 03-13 | `void ledOnAll()` | เปิดทุกขาที่ลงทะเบียนเป็น LED | หนึ่งครั้ง | ร่าง |
| 03-14 | `void ledOffAll()` | ปิดทุกขาที่ลงทะเบียนเป็น LED | หนึ่งครั้ง | ร่าง |

## 04 · ไฟ RGB

| ID | รูปแบบเรียก | ผลที่คาดเมื่อทดสอบ | การทำงาน | ที่มา |
|---|---|---|---|---|
| 04-01 | `void rgbSet(int index, int r, int g, int b)` | แสดงสี RGB ที่ตำแหน่งเดียว | หนึ่งครั้ง | ร่าง |
| 04-02 | `void rgbAll(int r, int g, int b)` | แสดงสีเดียวกันทุกดวง | หนึ่งครั้ง | ร่าง |
| 04-03 | `void rgbOff(int index)` | ดับหนึ่งดวง | หนึ่งครั้ง | ร่าง |
| 04-04 | `void rgbOffAll()` | ดับทุกดวง | หนึ่งครั้ง | ร่าง |
| 04-05 | `void rgbBrightness(int percent)` | กำหนดความสว่างรวม | หนึ่งครั้ง | ร่าง |
| 04-06 | `int rgbGetBrightness()` | คืนความสว่างเป็นร้อยละ | หนึ่งครั้ง | ร่าง |
| 04-07 | `uint32_t rgbGetColor(int index)` | คืนสีที่สั่งในรูป 0xRRGGBB | หนึ่งครั้ง | ร่าง |
| 04-08 | `void rgbFill(int first, int count, int r, int g, int b)` | เติมสีช่วง first ถึง first+count−1 | หนึ่งครั้ง | ร่าง |
| 04-09 | `void rgbClear()` | ล้างสีในบัฟเฟอร์ | หนึ่งครั้ง | ร่าง |
| 04-10 | `void rgbShow()` | ส่งบัฟเฟอร์ไปแสดงจริง | หนึ่งครั้ง | ร่าง |
| 04-11 | `void rgbSetPacked(int index, uint32_t color)` | กำหนดสีด้วยค่า 24 บิต | หนึ่งครั้ง | ร่าง |
| 04-12 | `void rgbBlink(int index, uint32_t color, uint32_t ms, int count)` | ให้ดวงที่เลือกกระพริบตามจำนวนรอบ | รอ | ร่าง |
| 04-13 | `void rgbFade(int index, uint32_t color, uint32_t ms)` | ไล่จากสีปัจจุบันไปสีเป้าหมาย | รอ | ร่าง |
| 04-14 | `void rgbRainbow(uint32_t ms)` | ไล่สีรุ้งหนึ่งรอบในเวลาที่กำหนด | รอ | ร่าง |
| 04-15 | `void rgbStatus(int status)` | แสดงสีตามสถานะระบบ | หนึ่งครั้ง | ร่าง |

## 05 · เสียง

| ID | รูปแบบเรียก | ผลที่คาดเมื่อทดสอบ | การทำงาน | ที่มา |
|---|---|---|---|---|
| 05-01 | `void beep()` | เสียง 1000 Hz นาน 100 ms | รอ | ร่าง |
| 05-02 | `void beep(uint32_t hz, uint32_t ms)` | เล่นเสียงตามความถี่และเวลา | รอ | ร่าง |
| 05-03 | `void buzzerOn()` | เปิดเสียงด้วยความถี่ปัจจุบัน | หนึ่งครั้ง | ร่าง |
| 05-04 | `void buzzerOff()` | หยุดเสียง | หนึ่งครั้ง | ร่าง |
| 05-05 | `void buzzerTone(uint32_t hz)` | เปิดเสียงต่อเนื่อง | หนึ่งครั้ง | ร่าง |
| 05-06 | `void buzzerTone(uint32_t hz, uint32_t ms)` | เล่นเสียงตามเวลาแล้วหยุด | รอ | ร่าง |
| 05-07 | `void buzzerSetFrequency(uint32_t hz)` | ตั้งความถี่เริ่มต้น | หนึ่งครั้ง | ร่าง |
| 05-08 | `int buzzerFrequency()` | คืนความถี่ที่ตั้ง | หนึ่งครั้ง | ร่าง |
| 05-09 | `bool buzzerIsActive()` | รายงานว่ากำลังส่งเสียง | หนึ่งครั้ง | ร่าง |
| 05-10 | `void soundClick()` | เสียงกดปุ่ม | รอ | ร่าง |
| 05-11 | `void soundOK()` | เสียงยืนยัน | รอ | ร่าง |
| 05-12 | `void soundError()` | เสียงผิดพลาด | รอ | ร่าง |
| 05-13 | `void soundStart()` | เสียงเริ่มงาน | รอ | ร่าง |
| 05-14 | `void soundFinish()` | เสียงจบงาน | รอ | ร่าง |
| 05-15 | `void soundWarning()` | เสียงเตือน | รอ | ร่าง |
| 05-16 | `void soundNote(uint32_t hz, uint32_t ms)` | เล่นโน้ตหนึ่งตัวตามเวลา | รอ | ร่าง |
| 05-17 | `void soundRest(uint32_t ms)` | เว้นเสียงตามเวลา | รอ | ร่าง |
| 05-18 | `void soundRepeat(uint32_t hz, uint32_t onMs, uint32_t offMs, int count)` | เล่นเสียงซ้ำตามช่วงเปิดและพัก | รอ | ร่าง |

## 06 · มอเตอร์รายช่อง

| ID | รูปแบบเรียก | ผลที่คาดเมื่อทดสอบ | การทำงาน | ที่มา |
|---|---|---|---|---|
| 06-01 | `void setMotor(MotorChannel motor, int power)` | สั่งกำลังมีเครื่องหมายหนึ่งช่อง | หนึ่งครั้ง | ร่าง |
| 06-02 | `void setMotors(int p1, int p2, int p3, int p4)` | สั่ง M1–M4 ตามลำดับ | หนึ่งครั้ง | ร่าง |
| 06-03 | `void motorStop(MotorChannel motor)` | หยุดหนึ่งช่อง | หนึ่งครั้ง | ร่าง |
| 06-04 | `void motorStopAll()` | หยุดทั้งสี่ช่องรวมช่องกลไก | หนึ่งครั้ง | ร่าง |
| 06-05 | `void motorBrake(MotorChannel motor)` | เบรกหนึ่งช่อง | หนึ่งครั้ง | ร่าง |
| 06-06 | `void motorBrakeAll()` | เบรกทั้งสี่ช่อง | หนึ่งครั้ง | ร่าง |
| 06-07 | `void motorSetReverse(MotorChannel motor, bool on)` | กำหนดกลับทิศไฟฟ้ารายช่อง | หนึ่งครั้ง | ร่าง |
| 06-08 | `bool motorGetReverse(MotorChannel motor)` | อ่านสถานะกลับทิศ | หนึ่งครั้ง | ร่าง |
| 06-09 | `void motorSetLimit(MotorChannel motor, int limit)` | จำกัดขนาดกำลังรายช่อง | หนึ่งครั้ง | ร่าง |
| 06-10 | `int motorGetLimit(MotorChannel motor)` | อ่านเพดานกำลัง | หนึ่งครั้ง | ร่าง |
| 06-11 | `void motorSetRamp(MotorChannel motor, uint32_t ms)` | ตั้งเวลาค่อย ๆ เปลี่ยนกำลัง | หนึ่งครั้ง | ร่าง |
| 06-12 | `uint32_t motorGetRamp(MotorChannel motor)` | อ่านเวลา ramp | หนึ่งครั้ง | ร่าง |
| 06-13 | `int motorTarget(MotorChannel motor)` | อ่านกำลังเป้าหมาย | หนึ่งครั้ง | ร่าง |
| 06-14 | `int motorOutput(MotorChannel motor)` | อ่านกำลังที่ส่งจริงหลังจำกัด | หนึ่งครั้ง | ร่าง |
| 06-15 | `void motorForward(MotorChannel motor, int speed)` | สั่งเดินหน้าหนึ่งช่อง | หนึ่งครั้ง | ร่าง |
| 06-16 | `void motorBackward(MotorChannel motor, int speed)` | สั่งถอยหลังหนึ่งช่อง | หนึ่งครั้ง | ร่าง |
| 06-17 | `bool motorIsRunning(MotorChannel motor)` | จริงเมื่อกำลังเอาต์พุตต่างจากศูนย์ | หนึ่งครั้ง | ร่าง |
| 06-18 | `bool motorIsRamping(MotorChannel motor)` | จริงเมื่อกำลังยังไล่สู่เป้าหมาย | หนึ่งครั้ง | ร่าง |
| 06-19 | `void motorUpdate()` | ประมวลผล ramp หนึ่งครั้ง | หนึ่งครั้ง | ร่าง |
| 06-20 | `void motorRun_time(MotorChannel motor, int power, int time_ms)` | ขับหนึ่งช่องตามเวลาแล้วหยุดช่องนั้น | รอ | ร่าง |
| 06-21 | `void motorResetConfig(MotorChannel motor)` | คืนการตั้งค่าของช่องหลังหยุด | หนึ่งครั้ง | ร่าง |
| 06-22 | `void motorResetAllConfig()` | คืนการตั้งค่าทุกช่องหลังหยุด | หนึ่งครั้ง | ร่าง |

## 07 · ระบบขับเคลื่อน

| ID | รูปแบบเรียก | ผลที่คาดเมื่อทดสอบ | Drive Trim | การทำงาน | ที่มา |
|---|---|---|---|---|
| DR-01 | `void setDrive4WD(MotorChannel fl, MotorChannel fr, MotorChannel rl, MotorChannel rr)` | ตั้งผังซ้ายหน้า ขวาหน้า ซ้ายหลัง ขวาหลัง | หนึ่งครั้ง | ไม่ใช้ | รอ | สเปกเดิม |
| DR-02 | `void setDrive2WD(MotorChannel left, MotorChannel right)` | ตั้งคู่ซ้ายและขวา ช่องอื่นสงวนให้กลไก | หนึ่งครั้ง | ไม่ใช้ | รอ | สเปกเดิม |
| DR-03 | `void moveForward(int speed)` | เดินหน้าต่อ ใช้ trim ฝั่งละครั้ง | หนึ่งครั้ง | ไม่ใช้ | รอ | สเปกเดิม |
| DR-04 | `void moveForward_time(int speed, int time_ms)` | เดินหน้าแบบชดเชยแล้วหยุดเมื่อครบเวลา | รอ | ไม่ใช้ | รอ | สเปกเดิม |
| DR-05 | `void moveForward_time(int leftSpeed, int rightSpeed, int time_ms)` | ส่งกำลังแยกโดยตรงแล้วหยุดเมื่อครบเวลา | รอ | ไม่ใช้ | รอ | สเปกเดิม |
| DR-06 | `void stopMotors()` | หยุดเฉพาะช่องที่เป็นชุดขับ | หนึ่งครั้ง | ไม่ใช้ | รอ | สเปกเดิม |
| DR-07 | `void moveForward(int leftSpeed, int rightSpeed)` | เดินหน้าใช้กำลังซ้ายขวาโดยตรง | หนึ่งครั้ง | ไม่ใช้ | รอ | ร่าง |
| DR-08 | `void moveBackward(int speed)` | ถอยหลังด้วยขนาดกำลังชดเชย | หนึ่งครั้ง | ไม่ใช้ | รอ | ร่าง |
| DR-09 | `void moveBackward(int leftSpeed, int rightSpeed)` | ถอยหลังแยกขนาดกำลังสองฝั่ง | หนึ่งครั้ง | ไม่ใช้ | รอ | ร่าง |
| DR-10 | `void moveBackward_time(int speed, int time_ms)` | ถอยหลังตามเวลาแล้วหยุด | รอ | ไม่ใช้ | รอ | ร่าง |
| DR-11 | `void moveBackward_time(int leftSpeed, int rightSpeed, int time_ms)` | ถอยหลังแยกกำลังตามเวลาแล้วหยุด | รอ | ไม่ใช้ | รอ | ร่าง |
| DR-12 | `void turnLeft(int speed)` | หมุนซ้าย ล้อซ้ายถอย ขวาเดินหน้า | หนึ่งครั้ง | ไม่ใช้ | รอ | ร่าง |
| DR-13 | `void turnLeft_time(int speed, int time_ms)` | หมุนซ้ายตามเวลาแล้วหยุด | รอ | ไม่ใช้ | รอ | ร่าง |
| DR-14 | `void turnRight(int speed)` | หมุนขวา ซ้ายเดินหน้า ขวาถอย | หนึ่งครั้ง | ไม่ใช้ | รอ | ร่าง |
| DR-15 | `void turnRight_time(int speed, int time_ms)` | หมุนขวาตามเวลาแล้วหยุด | รอ | ไม่ใช้ | รอ | ร่าง |
| DR-16 | `void pivotLeft(int speed)` | เลี้ยวซ้ายโดยหยุดล้อซ้าย | หนึ่งครั้ง | ไม่ใช้ | รอ | ร่าง |
| DR-17 | `void pivotLeft_time(int speed, int time_ms)` | เลี้ยวรอบล้อซ้ายตามเวลาแล้วหยุด | รอ | ไม่ใช้ | รอ | ร่าง |
| DR-18 | `void pivotRight(int speed)` | เลี้ยวขวาโดยหยุดล้อขวา | หนึ่งครั้ง | ไม่ใช้ | รอ | ร่าง |
| DR-19 | `void pivotRight_time(int speed, int time_ms)` | เลี้ยวรอบล้อขวาตามเวลาแล้วหยุด | รอ | ไม่ใช้ | รอ | ร่าง |
| DR-20 | `void arcLeft(int inner, int outer)` | โค้งซ้ายด้วยกำลังวงในและวงนอก | หนึ่งครั้ง | ไม่ใช้ | รอ | ร่าง |
| DR-21 | `void arcRight(int inner, int outer)` | โค้งขวาด้วยกำลังวงในและวงนอก | หนึ่งครั้ง | ไม่ใช้ | รอ | ร่าง |
| DR-22 | `void drive(int leftPower, int rightPower)` | สั่งกำลังมีเครื่องหมายสองฝั่งโดยตรง | หนึ่งครั้ง | ไม่ใช้ | รอ | ร่าง |
| DR-23 | `void drive_time(int leftPower, int rightPower, int time_ms)` | ขับสองฝั่งตามเวลาแล้วหยุด | รอ | ไม่ใช้ | รอ | ร่าง |
| DR-24 | `void brakeMotors()` | เบรกเฉพาะช่องในชุดขับ | หนึ่งครั้ง | ไม่ใช้ | รอ | ร่าง |
| DR-25 | `void setDriveLimit(int limit)` | กำหนดเพดานของชุดขับ | หนึ่งครั้ง | ไม่ใช้ | รอ | ร่าง |
| DR-26 | `int getDriveLimit()` | อ่านเพดานชุดขับ | หนึ่งครั้ง | ไม่ใช้ | รอ | ร่าง |
| DR-27 | `void setDriveRamp(uint32_t ms)` | ตั้งเวลา ramp ชุดขับ | หนึ่งครั้ง | ไม่ใช้ | รอ | ร่าง |
| DR-28 | `uint32_t getDriveRamp()` | อ่านเวลา ramp ชุดขับ | หนึ่งครั้ง | ไม่ใช้ | รอ | ร่าง |

## 08 · ชดเชยและปรับเทียบมอเตอร์\n\n### กติกา Drive Trim ที่ใช้ร่วมกับหมวด 07\n\n`setDriveTrim(leftTrim, rightTrim)` กำหนดค่าชดเชยซ้าย/ขวาไว้ใช้กับคำสั่งแบบความเร็วค่าเดียวที่รองรับ Trim เท่านั้น ไม่ได้สั่งให้มอเตอร์หมุนเอง และไม่เปลี่ยนพฤติกรรมของคำสั่งที่รับความเร็วซ้าย/ขวาแยกกัน\n\n| รูปแบบ | ตัวอย่าง | ผลเมื่อ Trim ตั้งเป็น (-5, 0) |\n|---|---|---|\n| ความเร็วค่าเดียว — ใช้ Trim | `moveForward_time(150, 1000)` | กำลัง (145, 150) |\n| ความเร็วแยกซ้าย/ขวา — ไม่ใช้ Trim | `moveForward_time(150, 150, 1000)` | กำลัง (150, 150) |\n\nค่ากำลังที่แสดงเป็นค่าที่ส่งให้ไดรเวอร์ ไม่ใช่ความเร็วรอบจริงของล้อ

| ID | รูปแบบเรียก | ผลที่คาดเมื่อทดสอบ | การทำงาน | ที่มา |
|---|---|---|---|---|
| 08-01 | `void setDriveTrim(int leftTrim, int rightTrim)` | ตั้งค่าชดเชยสองฝั่ง | หนึ่งครั้ง | ร่าง |
| 08-02 | `int getLeftTrim()` | อ่านค่าฝั่งซ้าย | หนึ่งครั้ง | ร่าง |
| 08-03 | `int getRightTrim()` | อ่านค่าฝั่งขวา | หนึ่งครั้ง | ร่าง |
| 08-04 | `void resetDriveTrim()` | คืนสองฝั่งเป็นศูนย์ | หนึ่งครั้ง | ร่าง |
| 08-05 | `void setLeftTrim(int trim)` | ตั้งค่าฝั่งซ้าย | หนึ่งครั้ง | ร่าง |
| 08-06 | `void setRightTrim(int trim)` | ตั้งค่าฝั่งขวา | หนึ่งครั้ง | ร่าง |
| 08-07 | `void trimEnable(bool on)` | เปิดหรือพักการชดเชยฝั่ง | หนึ่งครั้ง | ร่าง |
| 08-08 | `bool trimEnabled()` | อ่านสถานะการชดเชย | หนึ่งครั้ง | ร่าง |
| 08-09 | `int trimPreviewLeft(int speed)` | คำนวณกำลังซ้ายโดยไม่ขับล้อ | หนึ่งครั้ง | ร่าง |
| 08-10 | `int trimPreviewRight(int speed)` | คำนวณกำลังขวาโดยไม่ขับล้อ | หนึ่งครั้ง | ร่าง |
| 08-11 | `void trimMotorSet(MotorChannel motor, int trim)` | ตั้งค่าชดเชยรายช่อง | หนึ่งครั้ง | ร่าง |
| 08-12 | `int trimMotorGet(MotorChannel motor)` | อ่านค่ารายช่อง | หนึ่งครั้ง | ร่าง |
| 08-13 | `void trimMotorReset(MotorChannel motor)` | ล้างค่าหนึ่งช่อง | หนึ่งครั้ง | ร่าง |
| 08-14 | `void trimMotorResetAll()` | ล้างค่าทุกช่อง | หนึ่งครั้ง | ร่าง |
| 08-15 | `void trimMotorEnable(bool on)` | เปิดการชดเชยรายช่อง | หนึ่งครั้ง | ร่าง |
| 08-16 | `bool trimMotorEnabled()` | อ่านสถานะชดเชยรายช่อง | หนึ่งครั้ง | ร่าง |
| 08-17 | `void trimForwardSet(MotorChannel motor, int trim)` | ตั้งค่าชดเชยเฉพาะเดินหน้า | หนึ่งครั้ง | ร่าง |
| 08-18 | `void trimBackwardSet(MotorChannel motor, int trim)` | ตั้งค่าชดเชยเฉพาะถอยหลัง | หนึ่งครั้ง | ร่าง |
| 08-19 | `int trimForwardGet(MotorChannel motor)` | อ่านค่าทิศเดินหน้า | หนึ่งครั้ง | ร่าง |
| 08-20 | `int trimBackwardGet(MotorChannel motor)` | อ่านค่าทิศถอย | หนึ่งครั้ง | ร่าง |
| 08-21 | `void trimDeadbandSet(MotorChannel motor, int limit)` | ตั้งช่วงกำลังที่ถือว่าหยุด | หนึ่งครั้ง | ร่าง |
| 08-22 | `int trimDeadbandGet(MotorChannel motor)` | อ่านช่วงที่ถือว่าหยุด | หนึ่งครั้ง | ร่าง |
| 08-23 | `int trimMotorPreview(MotorChannel motor, int power)` | คำนวณผลรายช่องโดยไม่หมุนล้อ | หนึ่งครั้ง | ร่าง |
| 08-24 | `void trimCalibrationBegin(MotorChannel motor)` | เริ่มปรับเทียบช่องที่เลือก | หนึ่งครั้ง | ร่าง |
| 08-25 | `bool trimCalibrationActive()` | อ่านสถานะปรับเทียบ | หนึ่งครั้ง | ร่าง |
| 08-26 | `int trimCalibrationMotor()` | อ่านช่องที่กำลังปรับเทียบ | หนึ่งครั้ง | ร่าง |
| 08-27 | `void trimCalibrationStep(int power)` | ทดสอบกำลังในช่องที่เลือก | หนึ่งครั้ง | ร่าง |
| 08-28 | `void trimCalibrationStop()` | หยุดการหมุนระหว่างปรับเทียบ | หนึ่งครั้ง | ร่าง |
| 08-29 | `void trimCalibrationAccept(int trim)` | หยุดและรับค่าชดเชย | หนึ่งครั้ง | ร่าง |
| 08-30 | `void trimCalibrationCancel()` | หยุดและกลับไปใช้ค่าเดิม | หนึ่งครั้ง | ร่าง |
| 08-31 | `void trimProfileCapture(int slot)` | เก็บการตั้งค่าปัจจุบันใน RAM | หนึ่งครั้ง | ร่าง |
| 08-32 | `bool trimProfileApply(int slot)` | นำค่าจากช่องความจำมาใช้ | หนึ่งครั้ง | ร่าง |
| 08-33 | `void trimProfileClear(int slot)` | ล้างช่องความจำ | หนึ่งครั้ง | ร่าง |
| 08-34 | `bool trimProfileExists(int slot)` | จริงเมื่อมีโปรไฟล์ | หนึ่งครั้ง | ร่าง |
| 08-35 | `void trimAdjustLeft(int delta)` | ปรับเพิ่มหรือลดค่าฝั่งซ้าย | หนึ่งครั้ง | ร่าง |
| 08-36 | `void trimAdjustRight(int delta)` | ปรับเพิ่มหรือลดค่าฝั่งขวา | หนึ่งครั้ง | ร่าง |
| 08-37 | `void trimAdjustMotor(MotorChannel motor, int delta)` | ปรับเพิ่มหรือลดค่ารายช่อง | หนึ่งครั้ง | ร่าง |

## 09 · เซอร์โว

| ID | รูปแบบเรียก | ผลที่คาดเมื่อทดสอบ | การทำงาน | ที่มา |
|---|---|---|---|---|
| 09-01 | `void servoAttach(int pin)` | ผูกขากับช่วง 1000–2000 µs | หนึ่งครั้ง | ร่าง |
| 09-02 | `void servoAttach(int pin, int minUs, int maxUs)` | ผูกขาด้วยช่วงพัลส์กำหนดเอง | หนึ่งครั้ง | ร่าง |
| 09-03 | `void servoDetach(int pin)` | หยุดส่งพัลส์ที่ขานี้ | หนึ่งครั้ง | ร่าง |
| 09-04 | `void servoDetachAll()` | หยุดพัลส์ทุกขาที่ผูก | หนึ่งครั้ง | ร่าง |
| 09-05 | `bool servoAttached(int pin)` | ตรวจว่าผูกขาแล้ว | หนึ่งครั้ง | ร่าง |
| 09-06 | `void servoWrite(int pin, int angle)` | สั่งมุมเป้าหมาย | หนึ่งครั้ง | ร่าง |
| 09-07 | `int servoRead(int pin)` | อ่านมุมที่สั่งล่าสุด | หนึ่งครั้ง | ร่าง |
| 09-08 | `void servoWriteUs(int pin, uint32_t us)` | สั่งพัลส์โดยตรง | หนึ่งครั้ง | ร่าง |
| 09-09 | `int servoReadUs(int pin)` | อ่านความกว้างพัลส์ล่าสุด | หนึ่งครั้ง | ร่าง |
| 09-10 | `void servoSetRange(int pin, int minAngle, int maxAngle)` | จำกัดช่วงมุมของกลไก | หนึ่งครั้ง | ร่าง |
| 09-11 | `int servoGetMinAngle(int pin)` | อ่านมุมต่ำสุด | หนึ่งครั้ง | ร่าง |
| 09-12 | `int servoGetMaxAngle(int pin)` | อ่านมุมสูงสุด | หนึ่งครั้ง | ร่าง |
| 09-13 | `void servoSetHome(int pin, int angle)` | ตั้งมุมพร้อมใช้ | หนึ่งครั้ง | ร่าง |
| 09-14 | `int servoGetHome(int pin)` | อ่านมุมพร้อมใช้ | หนึ่งครั้ง | ร่าง |
| 09-15 | `void servoHome(int pin)` | กลับมุมพร้อมใช้ | หนึ่งครั้ง | ร่าง |
| 09-16 | `void servoHomeAll()` | กลับมุมพร้อมใช้ทุกช่องตำแหน่ง | หนึ่งครั้ง | ร่าง |
| 09-17 | `void servoSetReverse(int pin, bool on)` | กลับแนวเพิ่มมุม | หนึ่งครั้ง | ร่าง |
| 09-18 | `bool servoGetReverse(int pin)` | อ่านสถานะกลับแนว | หนึ่งครั้ง | ร่าง |
| 09-19 | `void servoMove_time(int pin, int angle, int time_ms)` | ไล่มุมถึงเป้าหมายในเวลาที่ระบุ | รอ | ร่าง |
| 09-20 | `void servoSweep(int pin, int fromAngle, int toAngle, uint32_t stepMs)` | กวาดจากต้นไปปลายทีละองศา | รอ | ร่าง |
| 09-21 | `void servoStartMove(int pin, int angle, uint32_t ms)` | เริ่มไล่มุมแล้วคืนทันที | หนึ่งครั้ง | ร่าง |
| 09-22 | `void servoUpdate()` | อัปเดตการไล่มุม | หนึ่งครั้ง | ร่าง |
| 09-23 | `bool servoMoving(int pin)` | ตรวจว่ามีการไล่มุม | หนึ่งครั้ง | ร่าง |
| 09-24 | `void servoHold(int pin)` | หยุดไล่มุมและคงพัลส์ปัจจุบัน | หนึ่งครั้ง | ร่าง |
| 09-25 | `void servoHoldAll()` | คงพัลส์ทุกขาที่ผูก | หนึ่งครั้ง | ร่าง |
| 09-26 | `void servoSetOffset(int pin, int delta)` | ตั้งค่าชดเชยมุม | หนึ่งครั้ง | ร่าง |
| 09-27 | `int servoGetOffset(int pin)` | อ่านค่าชดเชยมุม | หนึ่งครั้ง | ร่าง |
| 09-28 | `void servo360Attach(int pin, int neutralUs)` | ผูกเซอร์โวหมุนต่อเนื่อง | หนึ่งครั้ง | ร่าง |
| 09-29 | `void servo360Write(int pin, int power)` | กำหนดทิศและกำลังหมุน | หนึ่งครั้ง | ร่าง |
| 09-30 | `void servo360Stop(int pin)` | ส่งพัลส์กลางเพื่อหยุด | หนึ่งครั้ง | ร่าง |
| 09-31 | `void servo360Write_time(int pin, int power, int time_ms)` | หมุนตามเวลาแล้วส่งพัลส์กลาง | รอ | ร่าง |
| 09-32 | `void servo360SetNeutral(int pin, int neutralUs)` | ตั้งพัลส์หยุด | หนึ่งครั้ง | ร่าง |
| 09-33 | `int servo360GetNeutral(int pin)` | อ่านพัลส์หยุด | หนึ่งครั้ง | ร่าง |

| 09-34 | `void servoAttach(int pin, int initialAngle)` | ผูกเซอร์โวพร้อมพัลส์มุมเริ่มต้นตาม v0.1.3 | หนึ่งครั้ง | ร่าง |

## 10 · อินพุตดิจิทัล

| ID | รูปแบบเรียก | ผลที่คาดเมื่อทดสอบ | การทำงาน | ที่มา |
|---|---|---|---|---|
| 10-01 | `void inputBegin(int pin, bool pullup)` | ตั้งขาเป็นอินพุตพร้อมตัวเลือก pull-up | หนึ่งครั้ง | ร่าง |
| 10-02 | `int inputRead(int pin)` | อ่านระดับขาดิบ | หนึ่งครั้ง | ร่าง |
| 10-03 | `bool inputActive(int pin)` | อ่านสถานะทำงานหลังแปลงขั้ว | หนึ่งครั้ง | ร่าง |
| 10-04 | `void inputSetActiveLow(int pin, bool on)` | เลือกระดับต่ำเป็น active | หนึ่งครั้ง | ร่าง |
| 10-05 | `bool inputActiveLow(int pin)` | อ่านขั้วที่เลือก | หนึ่งครั้ง | ร่าง |
| 10-06 | `void inputSetDebounce(int pin, uint32_t ms)` | ตั้งเวลายืนยันสถานะ | หนึ่งครั้ง | ร่าง |
| 10-07 | `uint32_t inputGetDebounce(int pin)` | อ่านเวลายืนยัน | หนึ่งครั้ง | ร่าง |
| 10-08 | `void inputUpdate(int pin)` | อัปเดตสถานะขาหนึ่งรอบ | หนึ่งครั้ง | ร่าง |
| 10-09 | `void inputUpdateAll()` | อัปเดตทุกขาที่ตั้งไว้ | หนึ่งครั้ง | ร่าง |
| 10-10 | `bool inputRose(int pin)` | มีขอบขึ้นในรอบล่าสุด | หนึ่งครั้ง | ร่าง |
| 10-11 | `bool inputFell(int pin)` | มีขอบลงในรอบล่าสุด | หนึ่งครั้ง | ร่าง |
| 10-12 | `bool inputChanged(int pin)` | มีการเปลี่ยนในรอบล่าสุด | หนึ่งครั้ง | ร่าง |
| 10-13 | `uint32_t inputStableMs(int pin)` | เวลาที่ระดับนิ่ง | หนึ่งครั้ง | ร่าง |
| 10-14 | `uint32_t inputActiveMs(int pin)` | ระยะ active ปัจจุบัน | หนึ่งครั้ง | ร่าง |
| 10-15 | `uint32_t inputInactiveMs(int pin)` | ระยะ inactive ปัจจุบัน | หนึ่งครั้ง | ร่าง |
| 10-16 | `uint32_t inputCounter(int pin)` | อ่านตัวนับขอบ | หนึ่งครั้ง | ร่าง |
| 10-17 | `void inputCounterReset(int pin)` | ล้างตัวนับ | หนึ่งครั้ง | ร่าง |
| 10-18 | `void inputCounterSet(int pin, int value)` | กำหนดค่าเริ่มต้นตัวนับ | หนึ่งครั้ง | ร่าง |
| 10-19 | `void inputCountEdge(int pin, int edge)` | เลือกขอบที่จะนับ | หนึ่งครั้ง | ร่าง |
| 10-20 | `void inputWaitActive(int pin)` | รอจน active | รอ | ร่าง |
| 10-21 | `void inputWaitInactive(int pin)` | รอจน inactive | รอ | ร่าง |
| 10-22 | `bool inputWaitActive(int pin, uint32_t ms)` | รอ active ภายในเวลา | รอ | ร่าง |
| 10-23 | `bool inputWaitInactive(int pin, uint32_t ms)` | รอ inactive ภายในเวลา | รอ | ร่าง |
| 10-24 | `bool inputWaitChange(int pin, uint32_t ms)` | รอขอบถัดไปภายในเวลา | รอ | ร่าง |
| 10-25 | `bool inputLatch(int pin)` | อ่านธงสะสมว่าเคย active | หนึ่งครั้ง | ร่าง |
| 10-26 | `void inputLatchClear(int pin)` | ล้างธงสะสม | หนึ่งครั้ง | ร่าง |
| 10-27 | `void inputEnableCounter(int pin, bool on)` | เปิดตัวนับขอบ | หนึ่งครั้ง | ร่าง |
| 10-28 | `bool inputCounterEnabled(int pin)` | อ่านสถานะตัวนับ | หนึ่งครั้ง | ร่าง |
| 10-29 | `void inputDetach(int pin)` | คืนขาออกจากการติดตาม | หนึ่งครั้ง | ร่าง |
| 10-30 | `bool inputConfigured(int pin)` | ตรวจว่าลงทะเบียนขาแล้ว | หนึ่งครั้ง | ร่าง |

## 11 · อนาล็อกและเซนเซอร์เส้น

| ID | รูปแบบเรียก | ผลที่คาดเมื่อทดสอบ | การทำงาน | ที่มา |
|---|---|---|---|---|
| 11-01 | `int adcRead(int pin)` | อ่าน ADC หนึ่งครั้ง | หนึ่งครั้ง | ร่าง |
| 11-02 | `int adcReadMean(int pin, int count)` | ค่าเฉลี่ยของตัวอย่าง | หนึ่งครั้ง | ร่าง |
| 11-03 | `int adcReadMin(int pin, int count)` | ค่าต่ำสุดของตัวอย่าง | หนึ่งครั้ง | ร่าง |
| 11-04 | `int adcReadMax(int pin, int count)` | ค่าสูงสุดของตัวอย่าง | หนึ่งครั้ง | ร่าง |
| 11-05 | `int adcReadMedian(int pin, int count)` | มัธยฐานของตัวอย่าง | หนึ่งครั้ง | ร่าง |
| 11-06 | `void adcSetResolution(int bits)` | กำหนดบิต ADC | หนึ่งครั้ง | ร่าง |
| 11-07 | `int adcGetResolution()` | อ่านจำนวนบิต | หนึ่งครั้ง | ร่าง |
| 11-08 | `void adcSetReferenceMv(int mv)` | ตั้งแรงดันอ้างอิงสำหรับแปลงค่า | หนึ่งครั้ง | ร่าง |
| 11-09 | `int adcGetReferenceMv()` | อ่านแรงดันอ้างอิง | หนึ่งครั้ง | ร่าง |
| 11-10 | `int adcReadMv(int pin)` | แปลงค่าเป็น mV | หนึ่งครั้ง | ร่าง |
| 11-11 | `void adcSetFilter(int pin, float alpha)` | ตั้งน้ำหนักตัวอย่างใหม่ | หนึ่งครั้ง | ร่าง |
| 11-12 | `float adcGetFilter(int pin)` | อ่านน้ำหนักตัวกรอง | หนึ่งครั้ง | ร่าง |
| 11-13 | `float adcFiltered(int pin)` | อ่านค่าผ่านตัวกรอง | หนึ่งครั้ง | ร่าง |
| 11-14 | `void adcResetFilter(int pin)` | ล้างสถานะตัวกรอง | หนึ่งครั้ง | ร่าง |
| 11-15 | `void adcSetThreshold(int pin, int threshold)` | ตั้งเกณฑ์รายขา | หนึ่งครั้ง | ร่าง |
| 11-16 | `int adcGetThreshold(int pin)` | อ่านเกณฑ์รายขา | หนึ่งครั้ง | ร่าง |
| 11-17 | `bool adcAbove(int pin)` | ตรวจค่าสูงกว่าเกณฑ์ | หนึ่งครั้ง | ร่าง |
| 11-18 | `bool adcBelow(int pin)` | ตรวจค่าต่ำกว่าเกณฑ์ | หนึ่งครั้ง | ร่าง |
| 11-19 | `void adcSetHysteresis(int pin, int width)` | กำหนดแถบกันสั่น | หนึ่งครั้ง | ร่าง |
| 11-20 | `int adcGetHysteresis(int pin)` | อ่านแถบกันสั่น | หนึ่งครั้ง | ร่าง |
| 11-21 | `void adcSetRange(int pin, int low, int high)` | กำหนดขอบช่วงปรับสเกล | หนึ่งครั้ง | ร่าง |
| 11-22 | `float adcNormalized(int pin)` | อ่านค่าปรับสเกล 0–1 | หนึ่งครั้ง | ร่าง |
| 11-23 | `void adcSetOffset(int pin, int delta)` | ตั้ง offset หน่วย ADC | หนึ่งครั้ง | ร่าง |
| 11-24 | `int adcGetOffset(int pin)` | อ่าน offset | หนึ่งครั้ง | ร่าง |
| 11-25 | `void adcSetGain(int pin, float gain)` | ตั้งอัตราขยาย | หนึ่งครั้ง | ร่าง |
| 11-26 | `float adcGetGain(int pin)` | อ่านอัตราขยาย | หนึ่งครั้ง | ร่าง |
| 11-27 | `void adcCalBegin(int pin)` | เริ่มเก็บค่าปรับเทียบ | หนึ่งครั้ง | ร่าง |
| 11-28 | `void adcCalSample(int pin)` | เพิ่มตัวอย่างหนึ่งค่า | หนึ่งครั้ง | ร่าง |
| 11-29 | `int adcCalMin(int pin)` | อ่านค่าต่ำสุดที่เก็บ | หนึ่งครั้ง | ร่าง |
| 11-30 | `int adcCalMax(int pin)` | อ่านค่าสูงสุดที่เก็บ | หนึ่งครั้ง | ร่าง |
| 11-31 | `bool adcCalEnd(int pin)` | ใช้ช่วงเมื่อ min < max | หนึ่งครั้ง | ร่าง |
| 11-32 | `void adcCalReset(int pin)` | ล้างข้อมูลปรับเทียบ | หนึ่งครั้ง | ร่าง |
| 11-33 | `void lineSetPins(int leftPin, int rightPin)` | กำหนดขาเซนเซอร์ซ้ายขวา | หนึ่งครั้ง | ร่าง |
| 11-34 | `int lineReadLeft()` | อ่านค่าซ้าย | หนึ่งครั้ง | ร่าง |
| 11-35 | `int lineReadRight()` | อ่านค่าขวา | หนึ่งครั้ง | ร่าง |
| 11-36 | `void lineSetThreshold(int leftThreshold, int rightThreshold)` | ตั้งเกณฑ์แยกฝั่ง | หนึ่งครั้ง | ร่าง |
| 11-37 | `int lineThresholdLeft()` | อ่านเกณฑ์ซ้าย | หนึ่งครั้ง | ร่าง |
| 11-38 | `int lineThresholdRight()` | อ่านเกณฑ์ขวา | หนึ่งครั้ง | ร่าง |
| 11-39 | `void lineSetBlackHigh(bool on)` | เลือกว่าพื้นดำให้ค่าสูง | หนึ่งครั้ง | ร่าง |
| 11-40 | `bool lineBlackHigh()` | อ่านขั้วดำ | หนึ่งครั้ง | ร่าง |
| 11-41 | `bool lineBlackLeft()` | ซ้ายพบดำ | หนึ่งครั้ง | ร่าง |
| 11-42 | `bool lineBlackRight()` | ขวาพบดำ | หนึ่งครั้ง | ร่าง |
| 11-43 | `bool lineBlackAny()` | อย่างน้อยหนึ่งฝั่งพบดำ | หนึ่งครั้ง | ร่าง |
| 11-44 | `bool lineBlackBoth()` | ทั้งสองฝั่งพบดำ | หนึ่งครั้ง | ร่าง |
| 11-45 | `bool lineWhiteLeft()` | ซ้ายพบขาว | หนึ่งครั้ง | ร่าง |
| 11-46 | `bool lineWhiteRight()` | ขวาพบขาว | หนึ่งครั้ง | ร่าง |
| 11-47 | `bool lineWhiteBoth()` | ทั้งสองฝั่งพบขาว | หนึ่งครั้ง | ร่าง |
| 11-48 | `int lineMask()` | บิต 0 ซ้าย บิต 1 ขวา เมื่อพบดำ | หนึ่งครั้ง | ร่าง |
| 11-49 | `float lineError()` | ผลต่างค่าปรับสเกลขวาลบซ้าย | หนึ่งครั้ง | ร่าง |
| 11-50 | `void lineSetHysteresis(int width)` | กำหนดแถบกันสั่นของเส้น | หนึ่งครั้ง | ร่าง |
| 11-51 | `int lineGetHysteresis()` | อ่านแถบกันสั่น | หนึ่งครั้ง | ร่าง |
| 11-52 | `void lineCaptureWhite()` | เก็บคู่ค่าพื้นขาว | หนึ่งครั้ง | ร่าง |
| 11-53 | `void lineCaptureBlack()` | เก็บคู่ค่าพื้นดำ | หนึ่งครั้ง | ร่าง |
| 11-54 | `bool lineApplyCalibration()` | คำนวณเกณฑ์กึ่งกลางรายฝั่งเมื่อข้อมูลใช้ได้ | หนึ่งครั้ง | ร่าง |
| 11-55 | `void lineResetCalibration()` | ล้างการปรับเทียบเส้น | หนึ่งครั้ง | ร่าง |
| 11-56 | `bool lineHasCalibration()` | ตรวจว่าข้อมูลพร้อม | หนึ่งครั้ง | ร่าง |
| 11-57 | `void lineFollowStep(int speed, float gain)` | ปรับกำลังล้อหนึ่งรอบตาม error และ gain | หนึ่งครั้ง | ร่าง |
| 11-58 | `void lineFollowStop()` | หยุดชุดขับ | หนึ่งครั้ง | ร่าง |

| 11-59 | `bool moveUntilBlack(int leftSpeed, int rightSpeed)` | ใช้ Trim แยกฝั่ง หยุดเมื่อพบดำหรือหมดเวลา 3000 ms | รอ | ร่าง |
| 11-60 | `bool moveUntilBlack(int leftSpeed, int rightSpeed, uint32_t timeoutMs)` | เหมือน 11-59 แต่กำหนด timeout | รอ | ร่าง |

## 12 · สื่อสารและ Debug

| ID | รูปแบบเรียก | ผลที่คาดเมื่อทดสอบ | การทำงาน | ที่มา |
|---|---|---|---|---|
| 12-01 | `void i2cBegin(int sda, int scl)` | เริ่มบัสด้วยขาที่เลือก | หนึ่งครั้ง | ร่าง |
| 12-02 | `void i2cEnd()` | จบบัส I2C | หนึ่งครั้ง | ร่าง |
| 12-03 | `void i2cSetClock(uint32_t hz)` | ตั้งนาฬิกาบัส | หนึ่งครั้ง | ร่าง |
| 12-04 | `uint32_t i2cClock()` | อ่านความถี่บัส | หนึ่งครั้ง | ร่าง |
| 12-05 | `bool i2cProbe(int address)` | ตรวจการตอบ ACK | หนึ่งครั้ง | ร่าง |
| 12-06 | `bool i2cWriteByte(int address, int data)` | ส่งหนึ่งไบต์ | หนึ่งครั้ง | ร่าง |
| 12-07 | `int i2cReadByte(int address)` | อ่านหนึ่งไบต์ คืน −1 เมื่อผิดพลาด | หนึ่งครั้ง | ร่าง |
| 12-08 | `int i2cReadReg(int address, int reg)` | อ่านรีจิสเตอร์หนึ่งไบต์ | หนึ่งครั้ง | ร่าง |
| 12-09 | `bool i2cWriteReg(int address, int reg, int data)` | เขียนรีจิสเตอร์หนึ่งไบต์ | หนึ่งครั้ง | ร่าง |
| 12-10 | `int i2cWrite(int address, const uint8_t* src, size_t length)` | ส่งบัฟเฟอร์ คืนจำนวนไบต์ | หนึ่งครั้ง | ร่าง |
| 12-11 | `int i2cRead(int address, uint8_t* dst, size_t length)` | อ่านใส่บัฟเฟอร์ คืนจำนวนไบต์ | หนึ่งครั้ง | ร่าง |
| 12-12 | `int i2cLastError()` | อ่านรหัสข้อผิดพลาดล่าสุด | หนึ่งครั้ง | ร่าง |
| 12-13 | `void uartBegin(int tx, int rx, uint32_t baud)` | เปิด UART ด้วยขาและ baud | หนึ่งครั้ง | ร่าง |
| 12-14 | `void uartEnd()` | ปิด UART | หนึ่งครั้ง | ร่าง |
| 12-15 | `int uartAvailable()` | จำนวนไบต์รออ่าน | หนึ่งครั้ง | ร่าง |
| 12-16 | `int uartRead()` | อ่านและนำหนึ่งไบต์ออก | หนึ่งครั้ง | ร่าง |
| 12-17 | `int uartPeek()` | อ่านไบต์หน้าโดยคงคิว | หนึ่งครั้ง | ร่าง |
| 12-18 | `int uartWrite(int data)` | ส่งหนึ่งไบต์ | หนึ่งครั้ง | ร่าง |
| 12-19 | `int uartWrite(const uint8_t* src, size_t length)` | ส่งชุดไบต์ | หนึ่งครั้ง | ร่าง |
| 12-20 | `int uartPrint(const char* message)` | พิมพ์ข้อความ คืนจำนวนไบต์ | หนึ่งครั้ง | ร่าง |
| 12-21 | `int uartPrintln(const char* message)` | พิมพ์ข้อความพร้อมขึ้นบรรทัด | หนึ่งครั้ง | ร่าง |
| 12-22 | `void uartFlush()` | รอให้ส่งออกครบ | รอ | ร่าง |
| 12-23 | `void uartSetTimeout(uint32_t ms)` | ตั้งเวลารอรับ | หนึ่งครั้ง | ร่าง |
| 12-24 | `int uartReadBytes(uint8_t* dst, size_t length)` | รับข้อมูลไม่เกินความยาวและเวลาที่ตั้ง | รอ | ร่าง |
| 12-25 | `void spiBegin(int sck, int mosi, int miso)` | ตั้งขาบัส SPI | หนึ่งครั้ง | ร่าง |
| 12-26 | `void spiEnd()` | ปิดบัส | หนึ่งครั้ง | ร่าง |
| 12-27 | `void spiSelect(int cs)` | ดึง CS ลง | หนึ่งครั้ง | ร่าง |
| 12-28 | `void spiRelease(int cs)` | คืน CS ขึ้น | หนึ่งครั้ง | ร่าง |
| 12-29 | `void spiBeginTransaction(uint32_t hz, int mode, bool msbFirst)` | เริ่มธุรกรรมด้วยรูปแบบสัญญาณ | หนึ่งครั้ง | ร่าง |
| 12-30 | `void spiEndTransaction()` | จบธุรกรรม | หนึ่งครั้ง | ร่าง |
| 12-31 | `int spiTransfer(int data)` | แลกข้อมูล 8 บิต | หนึ่งครั้ง | ร่าง |
| 12-32 | `int spiTransfer16(int word)` | แลกข้อมูล 16 บิต | หนึ่งครั้ง | ร่าง |
| 12-33 | `void spiTransfer(const uint8_t* src, uint8_t* dst, size_t length)` | แลกข้อมูลตามความยาว | หนึ่งครั้ง | ร่าง |
| 12-34 | `void serialBegin(uint32_t baud)` | เตรียม USB Serial | หนึ่งครั้ง | ร่าง |
| 12-35 | `int serialAvailable()` | จำนวนไบต์พร้อมอ่าน | หนึ่งครั้ง | ร่าง |
| 12-36 | `int serialRead()` | อ่านหนึ่งไบต์ | หนึ่งครั้ง | ร่าง |
| 12-37 | `int serialPeek()` | ดูไบต์หน้าโดยคงคิว | หนึ่งครั้ง | ร่าง |
| 12-38 | `void serialPrint(const char* message)` | พิมพ์ข้อความ | หนึ่งครั้ง | ร่าง |
| 12-39 | `void serialPrint(int value)` | พิมพ์จำนวนเต็ม | หนึ่งครั้ง | ร่าง |
| 12-40 | `void serialPrintln(const char* message)` | พิมพ์ข้อความพร้อมขึ้นบรรทัด | หนึ่งครั้ง | ร่าง |
| 12-41 | `void serialPrintln(int value)` | พิมพ์จำนวนพร้อมขึ้นบรรทัด | หนึ่งครั้ง | ร่าง |
| 12-42 | `void serialFlush()` | รอส่งครบ | รอ | ร่าง |
| 12-43 | `bool serialReady()` | ตรวจว่าพอร์ตพร้อม | หนึ่งครั้ง | ร่าง |
| 12-44 | `void debugEnable(bool on)` | กำหนดสถานะ Debug | หนึ่งครั้ง | ร่าง |
| 12-45 | `bool debugEnabled()` | อ่านสถานะ Debug | หนึ่งครั้ง | ร่าง |
| 12-46 | `void debugSetLevel(int level)` | ตั้งระดับการบันทึก | หนึ่งครั้ง | ร่าง |
| 12-47 | `int debugGetLevel()` | อ่านระดับ | หนึ่งครั้ง | ร่าง |
| 12-48 | `void debugPrint(const char* message)` | พิมพ์ข้อความเมื่อเปิด Debug | หนึ่งครั้ง | ร่าง |
| 12-49 | `void debugPrintln(const char* message)` | พิมพ์ข้อความและขึ้นบรรทัด | หนึ่งครั้ง | ร่าง |
| 12-50 | `void debugValue(const char* label, int value)` | แสดงชื่อกับค่า | หนึ่งครั้ง | ร่าง |
| 12-51 | `void debugHex(int value)` | แสดงเลขฐานสิบหก | หนึ่งครั้ง | ร่าง |
| 12-52 | `void debugTimestamp()` | พิมพ์เวลา ms | หนึ่งครั้ง | ร่าง |
| 12-53 | `void debugFlush()` | รอส่ง Debug ครบ | รอ | ร่าง |
| 12-54 | `void debugSetTimestamp(bool on)` | เปิดการเติมเวลาหน้าข้อความ | หนึ่งครั้ง | ร่าง |

## 13 · แรงดัน VIN และแบตเตอรี่

| ID | รูปแบบเรียก | ผลที่คาดเมื่อทดสอบ | การทำงาน | ที่มา |
|---|---|---|---|---|
| 13-01 | `int vinReadRaw()` | อ่าน ADC ดิบของ VIN | หนึ่งครั้ง | ร่าง |
| 13-02 | `int vinReadMv()` | อ่านแรงดันขาเข้าหน่วย mV | หนึ่งครั้ง | ร่าง |
| 13-03 | `float vinReadVolts()` | อ่านแรงดันหน่วย V | หนึ่งครั้ง | ร่าง |
| 13-04 | `int vinReadMeanMv(int count)` | เฉลี่ยแรงดันตามจำนวนครั้ง | หนึ่งครั้ง | ร่าง |
| 13-05 | `void vinSetScale(float gain)` | ตั้งตัวคูณแปลงแรงดัน | หนึ่งครั้ง | ร่าง |
| 13-06 | `float vinGetScale()` | อ่านตัวคูณ | หนึ่งครั้ง | ร่าง |
| 13-07 | `void vinSetOffsetMv(int delta)` | ตั้งค่าชดเชย mV | หนึ่งครั้ง | ร่าง |
| 13-08 | `int vinGetOffsetMv()` | อ่านค่าชดเชย | หนึ่งครั้ง | ร่าง |
| 13-09 | `void vinSetFilter(float alpha)` | ตั้งน้ำหนักตัวกรอง | หนึ่งครั้ง | ร่าง |
| 13-10 | `float vinGetFilter()` | อ่านน้ำหนัก | หนึ่งครั้ง | ร่าง |
| 13-11 | `int vinFilteredMv()` | อ่านค่าแรงดันที่กรองแล้ว | หนึ่งครั้ง | ร่าง |
| 13-12 | `void vinResetFilter()` | ล้างตัวกรอง | หนึ่งครั้ง | ร่าง |
| 13-13 | `void vinUpdate()` | เก็บตัวอย่างเมื่อถึงรอบ | หนึ่งครั้ง | ร่าง |
| 13-14 | `void vinSetInterval(uint32_t ms)` | ตั้งรอบเก็บตัวอย่าง | หนึ่งครั้ง | ร่าง |
| 13-15 | `uint32_t vinGetInterval()` | อ่านรอบเก็บ | หนึ่งครั้ง | ร่าง |
| 13-16 | `int vinMinMv()` | อ่านค่าน้อยสุดที่เก็บ | หนึ่งครั้ง | ร่าง |
| 13-17 | `int vinMaxMv()` | อ่านค่ามากสุดที่เก็บ | หนึ่งครั้ง | ร่าง |
| 13-18 | `void vinResetStats()` | ล้างสถิติ | หนึ่งครั้ง | ร่าง |
| 13-19 | `uint32_t vinSampleCount()` | อ่านจำนวนตัวอย่าง | หนึ่งครั้ง | ร่าง |
| 13-20 | `void batterySetRangeMv(int low, int high)` | ตั้งแรงดันที่นิยาม 0 และ 100% | หนึ่งครั้ง | ร่าง |
| 13-21 | `int batteryEmptyMv()` | อ่านจุด 0% | หนึ่งครั้ง | ร่าง |
| 13-22 | `int batteryFullMv()` | อ่านจุด 100% | หนึ่งครั้ง | ร่าง |
| 13-23 | `int batteryPercent()` | ประมาณเปอร์เซ็นต์แบบเชิงเส้นตามช่วง | หนึ่งครั้ง | ร่าง |
| 13-24 | `void batterySetLowMv(int mv)` | ตั้งเกณฑ์แบตต่ำ | หนึ่งครั้ง | ร่าง |
| 13-25 | `int batteryLowMv()` | อ่านเกณฑ์ต่ำ | หนึ่งครั้ง | ร่าง |
| 13-26 | `void batterySetCriticalMv(int mv)` | ตั้งเกณฑ์วิกฤต | หนึ่งครั้ง | ร่าง |
| 13-27 | `int batteryCriticalMv()` | อ่านเกณฑ์วิกฤต | หนึ่งครั้ง | ร่าง |
| 13-28 | `void batterySetHysteresisMv(int mv)` | ตั้งส่วนต่างเพื่อคืนสถานะ | หนึ่งครั้ง | ร่าง |
| 13-29 | `int batteryHysteresisMv()` | อ่านส่วนต่าง | หนึ่งครั้ง | ร่าง |
| 13-30 | `bool batteryIsLow()` | ตรวจว่าถึงระดับต่ำ | หนึ่งครั้ง | ร่าง |
| 13-31 | `bool batteryIsCritical()` | ตรวจระดับวิกฤต | หนึ่งครั้ง | ร่าง |
| 13-32 | `int batteryState()` | คืนสถานะแบตเตอรี่ | หนึ่งครั้ง | ร่าง |
| 13-33 | `uint32_t batteryLowDurationMs()` | ระยะเวลาต่อเนื่องที่อยู่ระดับต่ำ | หนึ่งครั้ง | ร่าง |
| 13-34 | `void batterySetAlertDelay(uint32_t ms)` | ตั้งเวลายืนยันก่อนแจ้งเตือน | หนึ่งครั้ง | ร่าง |
| 13-35 | `uint32_t batteryAlertDelay()` | อ่านเวลายืนยัน | หนึ่งครั้ง | ร่าง |
| 13-36 | `bool batteryAlertActive()` | ตรวจธงแจ้งเตือน | หนึ่งครั้ง | ร่าง |
| 13-37 | `void batteryClearAlert()` | ล้างธงแจ้งเตือน | หนึ่งครั้ง | ร่าง |
| 13-38 | `bool batteryReadingValid()` | ตรวจว่ามีตัวอย่างแรงดันที่ใช้ได้ | หนึ่งครั้ง | ร่าง |

## 14 · การเคลื่อนที่และความปลอดภัย

| ID | รูปแบบเรียก | ผลที่คาดเมื่อทดสอบ | การทำงาน | ที่มา |
|---|---|---|---|---|
| 14-01 | `void motionStop()` | สั่งหยุดการเคลื่อนที่ของรถ | หนึ่งครั้ง | ร่าง |
| 14-02 | `void motionBrake()` | สั่งเบรกชุดขับ | หนึ่งครั้ง | ร่าง |
| 14-03 | `void motionEnable(bool on)` | อนุญาตหรือพักคำสั่งเคลื่อนที่ | หนึ่งครั้ง | ร่าง |
| 14-04 | `bool motionEnabled()` | อ่านสถานะอนุญาต | หนึ่งครั้ง | ร่าง |
| 14-05 | `bool motionIsMoving()` | จริงเมื่อชุดขับมีกำลัง | หนึ่งครั้ง | ร่าง |
| 14-06 | `void motionSetTimeout(uint32_t ms)` | ตั้งอายุคำสั่งเคลื่อนที่ | หนึ่งครั้ง | ร่าง |
| 14-07 | `uint32_t motionGetTimeout()` | อ่านอายุที่ตั้ง | หนึ่งครั้ง | ร่าง |
| 14-08 | `bool motionTimedOut()` | ตรวจธงหมดเวลา | หนึ่งครั้ง | ร่าง |
| 14-09 | `void motionClearTimeout()` | ล้างธงหมดเวลา | หนึ่งครั้ง | ร่าง |
| 14-10 | `void motionUpdate()` | อัปเดตสถานะและตรวจอายุคำสั่ง | หนึ่งครั้ง | ร่าง |
| 14-11 | `void emergencySetButton(int pin)` | เลือกขาปุ่มหยุดฉุกเฉิน | หนึ่งครั้ง | ร่าง |
| 14-12 | `void emergencyEnable(bool on)` | เปิดการตรวจปุ่ม | หนึ่งครั้ง | ร่าง |
| 14-13 | `bool emergencyEnabled()` | อ่านสถานะการตรวจ | หนึ่งครั้ง | ร่าง |
| 14-14 | `void emergencyTrigger()` | เข้าสถานะหยุดฉุกเฉิน | หนึ่งครั้ง | ร่าง |
| 14-15 | `bool emergencyActive()` | ตรวจสถานะหยุดฉุกเฉิน | หนึ่งครั้ง | ร่าง |
| 14-16 | `bool emergencyReset()` | ปลดเมื่อเหตุหมดและปุ่มถูกปล่อย | หนึ่งครั้ง | ร่าง |
| 14-17 | `void emergencySetActiveLow(bool on)` | กำหนดขั้วปุ่ม | หนึ่งครั้ง | ร่าง |
| 14-18 | `bool emergencyGetActiveLow()` | อ่านขั้วปุ่ม | หนึ่งครั้ง | ร่าง |
| 14-19 | `void safetySetServoMode(int mode)` | เลือกพฤติกรรมเซอร์โวเมื่อหยุด | หนึ่งครั้ง | ร่าง |
| 14-20 | `int safetyGetServoMode()` | อ่านโหมดเซอร์โว | หนึ่งครั้ง | ร่าง |
| 14-21 | `void safetySetMotorMode(int mode)` | เลือกหยุดหรือเบรก | หนึ่งครั้ง | ร่าง |
| 14-22 | `int safetyGetMotorMode()` | อ่านโหมดมอเตอร์ | หนึ่งครั้ง | ร่าง |
| 14-23 | `void safetySetLowBatteryStop(bool on)` | เปิดการหยุดเมื่อแบตต่ำ | หนึ่งครั้ง | ร่าง |
| 14-24 | `bool safetyLowBatteryStop()` | อ่านการตั้งค่าหยุดแบตต่ำ | หนึ่งครั้ง | ร่าง |
| 14-25 | `void safetyPoll()` | ตรวจเหตุความปลอดภัยหนึ่งครั้ง | หนึ่งครั้ง | ร่าง |
| 14-26 | `bool safetyFaulted()` | ตรวจข้อผิดพลาดที่ค้าง | หนึ่งครั้ง | ร่าง |
| 14-27 | `int safetyFaultCode()` | อ่านรหัสเหตุปัจจุบัน | หนึ่งครั้ง | ร่าง |
| 14-28 | `bool safetyClearFault()` | ล้างเหตุที่สิ้นสุดแล้ว | หนึ่งครั้ง | ร่าง |
| 14-29 | `void watchdogStart(uint32_t ms)` | เริ่ม watchdog ด้วยเวลา ms | หนึ่งครั้ง | ร่าง |
| 14-30 | `void watchdogFeed()` | ต่ออายุ watchdog | หนึ่งครั้ง | ร่าง |
| 14-31 | `void watchdogStop()` | ขอหยุด watchdog ตาม backend ที่รองรับ | หนึ่งครั้ง | ร่าง |
| 14-32 | `bool watchdogActive()` | ตรวจสถานะ watchdog | หนึ่งครั้ง | ร่าง |
| 14-33 | `uint32_t watchdogTimeout()` | อ่านเวลา watchdog | หนึ่งครั้ง | ร่าง |
| 14-34 | `bool watchdogExpired()` | ตรวจเหตุหมดเวลา | หนึ่งครั้ง | ร่าง |
| 14-35 | `int watchdogResetCause()` | อ่านสาเหตุการรีเซ็ต | หนึ่งครั้ง | ร่าง |
| 14-36 | `int errorLogCount()` | อ่านจำนวนรายการ | หนึ่งครั้ง | ร่าง |
| 14-37 | `int errorLogCapacity()` | อ่านความจุ เริ่มต้น 32 | หนึ่งครั้ง | ร่าง |
| 14-38 | `void errorLogClear()` | ล้าง log | หนึ่งครั้ง | ร่าง |
| 14-39 | `int errorLogCode(int index)` | อ่านรหัสตามลำดับเก่าสุดก่อน | หนึ่งครั้ง | ร่าง |
| 14-40 | `uint32_t errorLogTime(int index)` | อ่านเวลา ms ตามลำดับ | หนึ่งครั้ง | ร่าง |
| 14-41 | `void errorLogPush(int code)` | เพิ่มรหัสพร้อมเวลาปัจจุบัน | หนึ่งครั้ง | ร่าง |
| 14-42 | `int errorLogLast()` | อ่านรหัสล่าสุด | หนึ่งครั้ง | ร่าง |
| 14-43 | `uint32_t errorLogDropped()` | นับรายการที่ถูกเขียนทับ | หนึ่งครั้ง | ร่าง |
| 14-44 | `void errorLogEnable(bool on)` | เปิดบันทึก | หนึ่งครั้ง | ร่าง |
| 14-45 | `bool errorLogEnabled()` | อ่านสถานะบันทึก | หนึ่งครั้ง | ร่าง |
| 14-46 | `uint32_t motionLastCommandMs()` | เวลา ms ของคำสั่งเคลื่อนที่ล่าสุด | หนึ่งครั้ง | ร่าง |
| 14-47 | `uint32_t motionIdleMs()` | เวลาที่ผ่านตั้งแต่คำสั่งล่าสุด | หนึ่งครั้ง | ร่าง |

## 15A · ติดตามเส้น

| ID | รูปแบบเรียก | ผลที่คาดเมื่อทดสอบ | การทำงาน | ที่มา |
|---|---|---|---|---|
| 15A-01 | `void lineTrackBegin()` | เริ่มติดตามด้วยผังเซนเซอร์ที่ตั้ง | หนึ่งครั้ง | ร่าง |
| 15A-02 | `void lineTrackSetSpeed(int speed)` | ตั้งกำลังฐาน | หนึ่งครั้ง | ร่าง |
| 15A-03 | `int lineTrackGetSpeed()` | อ่านกำลังฐาน | หนึ่งครั้ง | ร่าง |
| 15A-04 | `void lineTrackSetGains(float kp, float kd)` | ตั้ง P และ D | หนึ่งครั้ง | ร่าง |
| 15A-05 | `void lineTrackSetLimit(int limit)` | จำกัดกำลังล้อ | หนึ่งครั้ง | ร่าง |
| 15A-06 | `int lineTrackGetLimit()` | อ่านเพดาน | หนึ่งครั้ง | ร่าง |
| 15A-07 | `void lineTrackStep()` | ปรับล้อหนึ่งรอบ | หนึ่งครั้ง | ร่าง |
| 15A-08 | `void lineTrackStop()` | หยุดชุดขับและจบการติดตาม | หนึ่งครั้ง | ร่าง |
| 15A-09 | `bool lineTrackLost()` | ตรวจว่าไม่พบเส้น | หนึ่งครั้ง | ร่าง |
| 15A-10 | `uint32_t lineTrackLostMs()` | อ่านเวลาที่เส้นหาย | หนึ่งครั้ง | ร่าง |
| 15A-11 | `void lineTrackSetLostTimeout(uint32_t ms)` | ตั้งเวลาอนุโลมเมื่อเส้นหาย | หนึ่งครั้ง | ร่าง |
| 15A-12 | `uint32_t lineTrackGetLostTimeout()` | อ่านเวลาที่ตั้ง | หนึ่งครั้ง | ร่าง |
| 15A-13 | `void lineTrackSetRecovery(int mode)` | กำหนดรูปแบบค้นเส้น | หนึ่งครั้ง | ร่าง |
| 15A-14 | `int lineTrackGetRecovery()` | อ่านโหมดค้นเส้น | หนึ่งครั้ง | ร่าง |
| 15A-15 | `float lineTrackLastError()` | อ่าน error ล่าสุด | หนึ่งครั้ง | ร่าง |
| 15A-16 | `void lineTrackReset()` | ล้างประวัติการติดตาม | หนึ่งครั้ง | ร่าง |

## 15B · PID

| ID | รูปแบบเรียก | ผลที่คาดเมื่อทดสอบ | การทำงาน | ที่มา |
|---|---|---|---|---|
| 15B-01 | `void pidBegin(int slot, float kp, float ki, float kd)` | เริ่ม controller ช่อง 0–7 | หนึ่งครั้ง | ร่าง |
| 15B-02 | `void pidReset(int slot)` | ล้างประวัติและผลสะสม | หนึ่งครั้ง | ร่าง |
| 15B-03 | `void pidSetGains(int slot, float kp, float ki, float kd)` | ตั้งสัมประสิทธิ์สามตัว | หนึ่งครั้ง | ร่าง |
| 15B-04 | `float pidKp(int slot)` | อ่าน P | หนึ่งครั้ง | ร่าง |
| 15B-05 | `float pidKi(int slot)` | อ่าน I | หนึ่งครั้ง | ร่าง |
| 15B-06 | `float pidKd(int slot)` | อ่าน D | หนึ่งครั้ง | ร่าง |
| 15B-07 | `void pidSetTarget(int slot, float target)` | ตั้งค่าเป้าหมาย | หนึ่งครั้ง | ร่าง |
| 15B-08 | `float pidTarget(int slot)` | อ่านค่าเป้าหมาย | หนึ่งครั้ง | ร่าง |
| 15B-09 | `void pidSetLimits(int slot, float minOut, float maxOut)` | จำกัดเอาต์พุต | หนึ่งครั้ง | ร่าง |
| 15B-10 | `void pidSetIntegralLimits(int slot, float minOut, float maxOut)` | จำกัดส่วนสะสม | หนึ่งครั้ง | ร่าง |
| 15B-11 | `void pidSetInterval(int slot, uint32_t ms)` | ตั้งช่วงคำนวณ | หนึ่งครั้ง | ร่าง |
| 15B-12 | `uint32_t pidGetInterval(int slot)` | อ่านช่วงคำนวณ | หนึ่งครั้ง | ร่าง |
| 15B-13 | `void pidSetReverse(int slot, bool on)` | กลับทิศการแก้ error | หนึ่งครั้ง | ร่าง |
| 15B-14 | `bool pidReverse(int slot)` | อ่านสถานะกลับทิศ | หนึ่งครั้ง | ร่าง |
| 15B-15 | `float pidStep(int slot, float measured)` | คำนวณตามช่วงเวลาจากค่าที่วัด | หนึ่งครั้ง | ร่าง |
| 15B-16 | `float pidOutput(int slot)` | อ่านผลคำนวณล่าสุด | หนึ่งครั้ง | ร่าง |
| 15B-17 | `float pidError(int slot)` | อ่านความคลาดล่าสุด | หนึ่งครั้ง | ร่าง |
| 15B-18 | `float pidIntegral(int slot)` | อ่านพจน์อินทิกรัล | หนึ่งครั้ง | ร่าง |

## 15C · อัลตราโซนิก

| ID | รูปแบบเรียก | ผลที่คาดเมื่อทดสอบ | การทำงาน | ที่มา |
|---|---|---|---|---|
| 15C-01 | `void sonarBegin(int trig, int echo)` | ตั้งขาส่งและรับ | หนึ่งครั้ง | ร่าง |
| 15C-02 | `void sonarSetTimeout(uint32_t us)` | ตั้งเวลารอ echo | หนึ่งครั้ง | ร่าง |
| 15C-03 | `uint32_t sonarGetTimeout()` | อ่านเวลารอ | หนึ่งครั้ง | ร่าง |
| 15C-04 | `uint32_t sonarPulseUs()` | วัดเวลาพัลส์ | รอ | ร่าง |
| 15C-05 | `float sonarCm()` | วัดระยะ cm | รอ | ร่าง |
| 15C-06 | `float sonarMm()` | วัดระยะ mm | รอ | ร่าง |
| 15C-07 | `float sonarMedianCm(int count)` | วัดหลายครั้งและคืนค่ากลาง cm | รอ | ร่าง |
| 15C-08 | `bool sonarValid()` | ตรวจผลวัดล่าสุด | หนึ่งครั้ง | ร่าง |
| 15C-09 | `float sonarLastCm()` | อ่านระยะล่าสุดโดยไม่ยิงพัลส์ | หนึ่งครั้ง | ร่าง |
| 15C-10 | `uint32_t sonarAgeMs()` | อายุของผลล่าสุด | หนึ่งครั้ง | ร่าง |
| 15C-11 | `void sonarSetSoundSpeed(float mps)` | ตั้งความเร็วเสียง m/s | หนึ่งครั้ง | ร่าง |
| 15C-12 | `float sonarSoundSpeed()` | อ่านความเร็วเสียง | หนึ่งครั้ง | ร่าง |

## 15D · ล้อ Mecanum

| ID | รูปแบบเรียก | ผลที่คาดเมื่อทดสอบ | การทำงาน | ที่มา |
|---|---|---|---|---|
| 15D-01 | `void mecanumBegin(MotorChannel fl, MotorChannel fr, MotorChannel rl, MotorChannel rr)` | ตั้งผังสี่ล้อแบบ Mecanum | หนึ่งครั้ง | ร่าง |
| 15D-02 | `void mecanumDrive(int x, int y, int rotation)` | ผสมกำลังแกนขวา หน้า และหมุนขวา | หนึ่งครั้ง | ร่าง |
| 15D-03 | `void mecanumDrive_time(int x, int y, int rotation, int time_ms)` | เคลื่อนสามแกนตามเวลาแล้วหยุด | รอ | ร่าง |
| 15D-04 | `void mecanumForward(int speed)` | เดินหน้า | หนึ่งครั้ง | ร่าง |
| 15D-05 | `void mecanumBackward(int speed)` | ถอยหลัง | หนึ่งครั้ง | ร่าง |
| 15D-06 | `void mecanumLeft(int speed)` | เลื่อนซ้าย | หนึ่งครั้ง | ร่าง |
| 15D-07 | `void mecanumRight(int speed)` | เลื่อนขวา | หนึ่งครั้ง | ร่าง |
| 15D-08 | `void mecanumRotateLeft(int speed)` | หมุนซ้าย | หนึ่งครั้ง | ร่าง |
| 15D-09 | `void mecanumRotateRight(int speed)` | หมุนขวา | หนึ่งครั้ง | ร่าง |
| 15D-10 | `void mecanumDiagonal(int x, int y)` | เคลื่อนเฉียงโดยไม่หมุน | หนึ่งครั้ง | ร่าง |
| 15D-11 | `void mecanumStop()` | หยุดสี่ล้อ | หนึ่งครั้ง | ร่าง |
| 15D-12 | `void mecanumBrake()` | เบรกสี่ล้อ | หนึ่งครั้ง | ร่าง |
| 15D-13 | `void mecanumSetLimit(int limit)` | กำหนดเพดาน | หนึ่งครั้ง | ร่าง |
| 15D-14 | `int mecanumGetLimit()` | อ่านเพดาน | หนึ่งครั้ง | ร่าง |
| 15D-15 | `void mecanumSetTrim(MotorChannel motor, int trim)` | ตั้งชดเชยรายล้อ | หนึ่งครั้ง | ร่าง |
| 15D-16 | `int mecanumGetTrim(MotorChannel motor)` | อ่านค่าชดเชย | หนึ่งครั้ง | ร่าง |
| 15D-17 | `void mecanumResetTrim()` | ล้างค่าชดเชย | หนึ่งครั้ง | ร่าง |
| 15D-18 | `void mecanumSetRamp(uint32_t ms)` | ตั้ง ramp | หนึ่งครั้ง | ร่าง |
| 15D-19 | `uint32_t mecanumGetRamp()` | อ่าน ramp | หนึ่งครั้ง | ร่าง |
| 15D-20 | `int mecanumWheelTarget(MotorChannel motor)` | อ่านกำลังเป้าหมายล้อ | หนึ่งครั้ง | ร่าง |
| 15D-21 | `void mecanumUpdate()` | อัปเดตกำลัง | หนึ่งครั้ง | ร่าง |
| 15D-22 | `bool mecanumActive()` | ตรวจว่ายังมีคำสั่งเคลื่อนที่ | หนึ่งครั้ง | ร่าง |

## 15E · Encoder

| ID | รูปแบบเรียก | ผลที่คาดเมื่อทดสอบ | การทำงาน | ที่มา |
|---|---|---|---|---|
| 15E-01 | `void encoderBegin(int slot, int pinA, int pinB)` | เปิดตัวนับสองเฟส | หนึ่งครั้ง | ร่าง |
| 15E-02 | `void encoderEnd(int slot)` | ยกเลิกติดตามช่อง | หนึ่งครั้ง | ร่าง |
| 15E-03 | `int32_t encoderCount(int slot)` | อ่านจำนวนขอบมีเครื่องหมาย | หนึ่งครั้ง | ร่าง |
| 15E-04 | `void encoderReset(int slot)` | ตั้งตัวนับศูนย์ | หนึ่งครั้ง | ร่าง |
| 15E-05 | `void encoderSetCount(int slot, int32_t ticks)` | ตั้งค่าตัวนับ | หนึ่งครั้ง | ร่าง |
| 15E-06 | `void encoderSetReverse(int slot, bool on)` | กลับทิศการนับ | หนึ่งครั้ง | ร่าง |
| 15E-07 | `bool encoderReverse(int slot)` | อ่านสถานะกลับทิศ | หนึ่งครั้ง | ร่าง |
| 15E-08 | `void encoderSetPpr(int slot, int ppr)` | ตั้งจำนวน count ที่ถอดรหัสต่อรอบล้อ | หนึ่งครั้ง | ร่าง |
| 15E-09 | `int encoderPpr(int slot)` | อ่านจำนวน count ต่อรอบ | หนึ่งครั้ง | ร่าง |
| 15E-10 | `void encoderSetDiameterMm(int slot, float diameter)` | ตั้งเส้นผ่านศูนย์กลางล้อ | หนึ่งครั้ง | ร่าง |
| 15E-11 | `float encoderDiameterMm(int slot)` | อ่านเส้นผ่านศูนย์กลาง | หนึ่งครั้ง | ร่าง |
| 15E-12 | `float encoderTurns(int slot)` | อ่านจำนวนรอบสะสม | หนึ่งครั้ง | ร่าง |
| 15E-13 | `float encoderDegrees(int slot)` | อ่านมุมสะสมเป็นองศา | หนึ่งครั้ง | ร่าง |
| 15E-14 | `float encoderDistanceMm(int slot)` | อ่านระยะทางมีเครื่องหมาย | หนึ่งครั้ง | ร่าง |
| 15E-15 | `float encoderRpm(int slot)` | อ่านรอบต่อนาที | หนึ่งครั้ง | ร่าง |
| 15E-16 | `float encoderSpeedMmS(int slot)` | อ่านความเร็วเชิงเส้น | หนึ่งครั้ง | ร่าง |
| 15E-17 | `void encoderUpdate(int slot)` | คำนวณความเร็วหนึ่งช่อง | หนึ่งครั้ง | ร่าง |
| 15E-18 | `void encoderUpdateAll()` | คำนวณทุกช่อง | หนึ่งครั้ง | ร่าง |
| 15E-19 | `void encoderSetInterval(int slot, uint32_t ms)` | ตั้งช่วงคำนวณ | หนึ่งครั้ง | ร่าง |
| 15E-20 | `uint32_t encoderInterval(int slot)` | อ่านช่วงคำนวณ | หนึ่งครั้ง | ร่าง |
| 15E-21 | `int encoderDirection(int slot)` | คืน −1,0,1 ตามทิศล่าสุด | หนึ่งครั้ง | ร่าง |
| 15E-22 | `uint32_t encoderLastEdgeUs(int slot)` | เวลาไมโครวินาทีของขอบล่าสุด | หนึ่งครั้ง | ร่าง |
| 15E-23 | `bool encoderConfigured(int slot)` | ตรวจว่าเปิดช่องแล้ว | หนึ่งครั้ง | ร่าง |
| 15E-24 | `uint32_t encoderInvalidTransitions(int slot)` | นับการเปลี่ยนเฟสที่ผิดลำดับ | หนึ่งครั้ง | ร่าง |

## 15F · IMU

| ID | รูปแบบเรียก | ผลที่คาดเมื่อทดสอบ | การทำงาน | ที่มา |
|---|---|---|---|---|
| 15F-01 | `bool imuBegin(int address)` | เชื่อมต่อ IMU ตามที่อยู่ | หนึ่งครั้ง | ร่าง |
| 15F-02 | `bool imuUpdate()` | อ่านตัวอย่างใหม่ | หนึ่งครั้ง | ร่าง |
| 15F-03 | `bool imuReady()` | ตรวจว่าพร้อมใช้งาน | หนึ่งครั้ง | ร่าง |
| 15F-04 | `float imuAccelX()` | ความเร่ง X หน่วย g | หนึ่งครั้ง | ร่าง |
| 15F-05 | `float imuAccelY()` | ความเร่ง Y หน่วย g | หนึ่งครั้ง | ร่าง |
| 15F-06 | `float imuAccelZ()` | ความเร่ง Z หน่วย g | หนึ่งครั้ง | ร่าง |
| 15F-07 | `float imuGyroX()` | อัตราหมุน X องศา/วินาที | หนึ่งครั้ง | ร่าง |
| 15F-08 | `float imuGyroY()` | อัตราหมุน Y องศา/วินาที | หนึ่งครั้ง | ร่าง |
| 15F-09 | `float imuGyroZ()` | อัตราหมุน Z องศา/วินาที | หนึ่งครั้ง | ร่าง |
| 15F-10 | `float imuRoll()` | มุม roll องศา | หนึ่งครั้ง | ร่าง |
| 15F-11 | `float imuPitch()` | มุม pitch องศา | หนึ่งครั้ง | ร่าง |
| 15F-12 | `float imuYaw()` | มุม yaw สัมพัทธ์ องศา | หนึ่งครั้ง | ร่าง |
| 15F-13 | `void imuZeroYaw()` | ตั้งมุมอ้างอิง yaw เป็นศูนย์ | หนึ่งครั้ง | ร่าง |
| 15F-14 | `bool imuCalibrate(int count)` | เก็บตัวอย่างขณะอยู่นิ่งเพื่อหาค่า bias | รอ | ร่าง |

## 15G · USB Gamepad

| ID | รูปแบบเรียก | ผลที่คาดเมื่อทดสอบ | การทำงาน | ที่มา |
|---|---|---|---|---|
| 15G-01 | `bool gamepadBegin()` | เริ่มระบบรับจอย | หนึ่งครั้ง | ร่าง |
| 15G-02 | `void gamepadUpdate()` | ประมวลผลรายงานล่าสุด | หนึ่งครั้ง | ร่าง |
| 15G-03 | `bool gamepadConnected()` | ตรวจว่าจอยเชื่อมต่อ | หนึ่งครั้ง | ร่าง |
| 15G-04 | `bool gamepadButton(int button)` | อ่านสถานะปุ่ม | หนึ่งครั้ง | ร่าง |
| 15G-05 | `bool gamepadPressed(int button)` | ขอบกดในรอบล่าสุด | หนึ่งครั้ง | ร่าง |
| 15G-06 | `bool gamepadReleased(int button)` | ขอบปล่อยในรอบล่าสุด | หนึ่งครั้ง | ร่าง |
| 15G-07 | `int gamepadLeftX()` | แกน X ซ้าย | หนึ่งครั้ง | ร่าง |
| 15G-08 | `int gamepadLeftY()` | แกน Y ซ้าย | หนึ่งครั้ง | ร่าง |
| 15G-09 | `int gamepadRightX()` | แกน X ขวา | หนึ่งครั้ง | ร่าง |
| 15G-10 | `int gamepadRightY()` | แกน Y ขวา | หนึ่งครั้ง | ร่าง |
| 15G-11 | `int gamepadLeftTrigger()` | แรงกดไกซ้าย | หนึ่งครั้ง | ร่าง |
| 15G-12 | `int gamepadRightTrigger()` | แรงกดไกขวา | หนึ่งครั้ง | ร่าง |
| 15G-13 | `int gamepadHat()` | ทิศ D-pad | หนึ่งครั้ง | ร่าง |
| 15G-14 | `void gamepadSetDeadzone(int limit)` | ตั้งช่วงกลางที่ถือว่าเป็นศูนย์ | หนึ่งครั้ง | ร่าง |
| 15G-15 | `int gamepadDeadzone()` | อ่านช่วงกลาง | หนึ่งครั้ง | ร่าง |
| 15G-16 | `uint32_t gamepadAgeMs()` | อายุรายงานล่าสุด | หนึ่งครั้ง | ร่าง |
| 15G-17 | `uint32_t gamepadButtons()` | อ่านบิตปุ่มรวม | หนึ่งครั้ง | ร่าง |
| 15G-18 | `int gamepadVendorId()` | อ่าน USB vendor ID | หนึ่งครั้ง | ร่าง |
| 15G-19 | `int gamepadProductId()` | อ่าน USB product ID | หนึ่งครั้ง | ร่าง |
| 15G-20 | `void gamepadResetEdges()` | ล้างสถานะขอบที่เก็บ | หนึ่งครั้ง | ร่าง |

## 15H · OLED

| ID | รูปแบบเรียก | ผลที่คาดเมื่อทดสอบ | การทำงาน | ที่มา |
|---|---|---|---|---|
| 15H-01 | `bool oledBegin(int address, int width, int height)` | เชื่อมต่อจอด้วยขนาดพิกเซล | หนึ่งครั้ง | ร่าง |
| 15H-02 | `void oledClear()` | ล้างบัฟเฟอร์จอ | หนึ่งครั้ง | ร่าง |
| 15H-03 | `void oledShow()` | ส่งบัฟเฟอร์ขึ้นจอ | หนึ่งครั้ง | ร่าง |
| 15H-04 | `void oledCursor(int x, int y)` | ย้ายจุดเริ่มข้อความ | หนึ่งครั้ง | ร่าง |
| 15H-05 | `void oledTextSize(int scale)` | กำหนดตัวคูณขนาดอักษร | หนึ่งครั้ง | ร่าง |
| 15H-06 | `void oledTextColor(bool on)` | เลือกพิกเซลสว่างหรือดับ | หนึ่งครั้ง | ร่าง |
| 15H-07 | `void oledPrint(const char* message)` | เขียนข้อความ | หนึ่งครั้ง | ร่าง |
| 15H-08 | `void oledPrint(int value)` | เขียนจำนวน | หนึ่งครั้ง | ร่าง |
| 15H-09 | `void oledPrintln(const char* message)` | เขียนข้อความและขึ้นบรรทัด | หนึ่งครั้ง | ร่าง |
| 15H-10 | `void oledPixel(int x, int y, bool on)` | วาดจุด | หนึ่งครั้ง | ร่าง |
| 15H-11 | `void oledLine(int x, int y, int x2, int y2, bool on)` | วาดเส้นระหว่างสองจุด | หนึ่งครั้ง | ร่าง |
| 15H-12 | `void oledRect(int x, int y, int width, int height, bool on)` | วาดกรอบ | หนึ่งครั้ง | ร่าง |
| 15H-13 | `void oledFillRect(int x, int y, int width, int height, bool on)` | ระบายสี่เหลี่ยม | หนึ่งครั้ง | ร่าง |
| 15H-14 | `void oledInvert(bool on)` | กลับสีจอ | หนึ่งครั้ง | ร่าง |
| 15H-15 | `void oledContrast(int level)` | ปรับ contrast | หนึ่งครั้ง | ร่าง |
| 15H-16 | `void oledSleep()` | พักจอ | หนึ่งครั้ง | ร่าง |
| 15H-17 | `void oledWake()` | ปลุกจอ | หนึ่งครั้ง | ร่าง |
| 15H-18 | `bool oledReady()` | ตรวจว่าจอพร้อม | หนึ่งครั้ง | ร่าง |

## 15I · ADC และ GPIO Expander

| ID | รูปแบบเรียก | ผลที่คาดเมื่อทดสอบ | การทำงาน | ที่มา |
|---|---|---|---|---|
| 15I-01 | `bool extAdcBegin(int address)` | เชื่อมต่อ ADC ภายนอก | หนึ่งครั้ง | ร่าง |
| 15I-02 | `int extAdcRead(int channel)` | อ่าน ADC ดิบ | หนึ่งครั้ง | ร่าง |
| 15I-03 | `float extAdcReadMv(int channel)` | อ่านแรงดัน mV | หนึ่งครั้ง | ร่าง |
| 15I-04 | `void extAdcSetGain(float gain)` | ตั้งอัตราขยาย | หนึ่งครั้ง | ร่าง |
| 15I-05 | `float extAdcGetGain()` | อ่านอัตราขยาย | หนึ่งครั้ง | ร่าง |
| 15I-06 | `void extAdcSetRate(uint32_t hz)` | ตั้งอัตราสุ่มตัวอย่างต่อวินาที | หนึ่งครั้ง | ร่าง |
| 15I-07 | `int extAdcGetRate()` | อ่านอัตราสุ่ม | หนึ่งครั้ง | ร่าง |
| 15I-08 | `bool extAdcReady()` | ตรวจว่า ADC พร้อม | หนึ่งครั้ง | ร่าง |
| 15I-09 | `bool extGpioBegin(int address)` | เชื่อมต่อ GPIO expander | หนึ่งครั้ง | ร่าง |
| 15I-10 | `void extGpioMode(int channel, int mode)` | ตั้งโหมดขา | หนึ่งครั้ง | ร่าง |
| 15I-11 | `void extGpioWrite(int channel, bool on)` | สั่งระดับขา | หนึ่งครั้ง | ร่าง |
| 15I-12 | `bool extGpioRead(int channel)` | อ่านระดับขา | หนึ่งครั้ง | ร่าง |
| 15I-13 | `void extGpioWritePort(int mask)` | เขียนบิตทั้งพอร์ต | หนึ่งครั้ง | ร่าง |
| 15I-14 | `int extGpioReadPort()` | อ่านบิตทั้งพอร์ต | หนึ่งครั้ง | ร่าง |
| 15I-15 | `void extGpioToggle(int channel)` | สลับเอาต์พุตขา | หนึ่งครั้ง | ร่าง |
| 15I-16 | `bool extGpioReady()` | ตรวจว่าชิป GPIO พร้อม | หนึ่งครั้ง | ร่าง |

## งานที่ต้องปิดก่อนตรึง header

1. เทียบชื่อและความเข้ากันได้ของทุก overload กับสเก็ตช์จริง โดยเฉพาะบทที่นักเรียนประกาศฟังก์ชันเอง ตรวจชนิด MotorChannel และชื่อ M1–M4 กับ core
2. กำหนดค่าคงที่สำหรับ mode, edge, status, error code, ค่าคืนเมื่ออุปกรณ์ขาดหรือ timeout, จำนวน slot และนโยบายบัฟเฟอร์ ให้ทุกคำสั่งที่เกี่ยวข้องอ้างตารางเดียวกัน
3. ตรวจ mapping และสัญญาณไดรเวอร์กับบอร์ดจริง กำหนดความต่างของ coast/brake และทิศกลับรายมอเตอร์ ทดสอบก่อนสั่งสี่ช่องพร้อมกัน
4. ระบุรุ่นเซนเซอร์/ชิปและ dependency ที่ผ่านทดสอบสำหรับ IMU, OLED, expander, USB host ตรวจการแย่งขาและทรัพยากรเมื่อใช้กับ servo รวมถึงการอ่าน VIN และอัตราส่วนวงจรจริงก่อนรายงานแรงดัน
5. ตรวจชนิดและข้อจำกัดของ watchdog เทียบกับ backend และทดสอบการรีเซ็ต ยืนยันว่าจะใช้ watchdog ฮาร์ดแวร์หรือซอฟต์แวร์ก่อนรับรอง watchdogStop/Expired
6. ตรวจชุดตัวอย่าง 00–10 ด้วย Arduino core จริง ทดสอบขอบเขตทุกหมวด และทดสอบการติดตั้งผ่าน Library Manager หลังลงทะเบียน release
