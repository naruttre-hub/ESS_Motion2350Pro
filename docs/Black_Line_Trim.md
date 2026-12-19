# 09 Stop Black Line — Drive Trim (v0.1.3 Candidate)

สถานะ: รุ่นทดสอบ ไม่ใช่ Release; รอตรวจรับฮาร์ดแวร์จริง

## ต่ออุปกรณ์
- M1 ซ้าย, M2 ขวา (2WD), GP20 ปุ่มเริ่ม, GP26 เซนเซอร์ซ้าย, GP27 เซนเซอร์ขวา
- เรียก motionBegin() ก่อนใช้งานเพื่อกำหนด ADC 12 บิต (0–4095)
- วัดค่าบนพื้นขาวและดำของแต่ละข้างก่อนทดสอบ; ตัวเลขด้านล่างเป็นตัวอย่างจากรถที่ครูวัด ไม่ใช่ค่ากลางสำหรับรถทุกคัน

| เซนเซอร์ | ขาว | ดำ | Threshold = (ขาว + ดำ)/2 |
|---|---:|---:|---:|
| GP26 | 2500 | 1650 | 2075 |
| GP27 | 3500 | 2650 | 3075 |

```cpp
#include <ESS_Motion2350Pro.h>

void setup() {
  motionBegin();
  setDrive2WD(M1, M2);
  lineSetThreshold(2075, 3075);
  lineSetBlackHigh(false);  // พื้นดำมีค่าต่ำกว่าพื้นขาว
  setDriveTrim(-10, 5);    // ตัวอย่าง ต้องปรับตามรถจริง
}
void loop() {
  waitSW_20();
  if (moveUntilBlack(100, 100)) {
    soundOK();
  } else {
    soundError();
  }
}
```

## API
| คำสั่ง | ผล |
|---|---|
| lineSetThreshold(left, right) | กำหนดเกณฑ์ 0–4095; ค่าไม่ถูกต้องยกเลิกเกณฑ์ทั้งสอง |
| lineSetBlackHigh(false) | ดำเมื่อค่า <= threshold; ค่าเริ่มต้น |
| lineSetBlackHigh(true) | ดำเมื่อค่า >= threshold |
| moveUntilBlack(leftSpeed, rightSpeed) | ใช้ Trim, timeout 3000 ms |
| moveUntilBlack(leftSpeed, rightSpeed, timeoutMs) | ใช้ Trim, กำหนดเวลาเป็น ms |

คืน true เมื่อพบดำด้านใดด้านหนึ่ง (รวมถึงกรณีอยู่บนเส้นแล้วก่อนเริ่ม); false เมื่อหมดเวลา เกณฑ์ไม่ถูกต้อง หรือ timeout เป็น 0. หยุดชุดขับทุกทางออก. คำสั่งเป็น blocking; ไม่ใช่ระบบเบรกฉุกเฉินทางฮาร์ดแวร์. กำลัง 100/100 กับ Trim -10/+5 ได้ 90/105; จำกัด 0–255 และความเร็ว <=0 ไม่ถูกเพิ่มด้วย Trim. moveForward(left,right) และ moveForward_time(left,right,ms) ยังไม่ใช้ Trim ตามมาตรฐานเดิม.

## ตรวจรับ
1. ยกล้อให้พ้นพื้นก่อนทดสอบ เปิดบอร์ดแล้วมอเตอร์ต้องหยุด
2. ทดสอบ Trim 0/0 และ -10/+5; ตรวจทิศทางและกำลังจริง
3. ทดสอบพบดำซ้าย ขวา ทั้งสอง และกรณีอยู่บนดำก่อนเริ่ม
4. ไม่พบดำ: หยุดภายใน timeout; เกณฑ์ -1 หรือ timeout 0: ไม่เริ่ม
5. ทดสอบ Servo และ Sound จากตัวอย่างเดิมแยกกัน

ผลซอฟต์แวร์ Candidate ก่อนรวมเอกสาร: [Arduino + Black Line mock](https://github.com/naruttre-hub/ESS_Motion2350Pro/actions/runs/50486306584), [Sound + Servo mock](https://github.com/naruttre-hub/ESS_Motion2350Pro/actions/runs/50486306655) (SHA 395cbe0227bd60be8497aa33caf7f1a0e169e7d0). ผลฮาร์ดแวร์ของคำสั่งใหม่: ยังไม่ทดสอบ. ต้องตรวจ CI ของ commit ใหม่แยกต่างหากก่อนเผยแพร่.
