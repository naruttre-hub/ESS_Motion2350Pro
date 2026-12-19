# 0.1.3 — Black Line & Drive Trim (2026-12-19)

- เพิ่ม moveUntilBlack(leftSpeed, rightSpeed) และ overload กำหนด timeout; ใช้ Drive Trim แยกฝั่งโดยไม่เปลี่ยนคำสั่งเดินหน้าเดิม
- เพิ่ม lineSetThreshold และ lineSetBlackHigh; ค่าเริ่มต้นพื้นดำต่ำกว่าพื้นขาว; หยุดเมื่อพบดำด้านใดด้านหนึ่งหรือหมดเวลา
- ปรับ examples/09 และเปลี่ยนชื่อฟังก์ชันเฉพาะที่ชนกับ API ใหม่ในบท 10; คงบทเรียนเขียนเองและโค้ด Servo/Sound เดิม
- [Arduino Compile และ Black Line/Servo regression](https://github.com/naruttre-hub/ESS_Motion2350Pro/actions/runs/50491735552) และ [Sound/Servo regression](https://github.com/naruttre-hub/ESS_Motion2350Pro/actions/runs/50491735527) ผ่านทั้งสอง Workflow บน `0f1f4a2745d4b19f20ba4e9fd88cc9bcab62bb9f`
- ผู้ใช้งานยืนยันผลตรวจรับบนบอร์ดจริงครบ 16/16 รายการ เมื่อ 19 ธันวาคม 2026 ([บันทึกผล](https://github.com/naruttre-hub/ESS_Motion2350Pro/pull/19#issuecomment-7868150806)); ZIP ที่ส่งทดสอบอ้างอิง `0f1f4a2745d4b19f20ba4e9fd88cc9bcab62bb9f` (ไม่ได้ตรวจ hash ของไฟล์ติดตั้งจริงแยกต่างหาก)
- ไม่เปลี่ยน Source Code หลังตรวจรับ; Release workflow ตรวจ CI ของ commit เอกสารสุดท้ายก่อนสร้าง Tag

# 0.1.2 — Servo Safety Hotfix + Sound (2026-12-19)

- เพิ่ม overload servoAttach(pin, initialAngle) ให้กำหนดตำแหน่งแรกโดยตรง โดยคง signature เดิมไว้
- servoDetach() ตั้งขาสัญญาณ LOW หลังหยุดพัลส์; ไม่ตัดไฟ Servo
- ตัวอย่างตีลูกบาศก์ทั้งหมด: Ready 150°, Kick 45°, กลับ 150°, Detach; ไม่ส่งพัลส์ระหว่างรอ
- เพิ่มการทดสอบจำลองลำดับพัลส์และการปิดสัญญาณ; ผ่านการทดสอบจำลอง 6/6
- เพิ่มหมวด Sound & Buzzer จำนวน 18 รูปแบบจาก v0.2.0 (GP22) โดยแยก Source Code เป็น Sound.cpp; ไม่เปลี่ยน Servo Hotfix ที่ทดสอบผ่านแล้ว
- เพิ่มตัวอย่างเสียงแยกและตัวอย่าง Servo ร่วมกับเสียงแบบไม่ทับช่วง Attach; ผู้ใช้งานยืนยันผ่านบอร์ดจริงทั้ง Servo, เสียง และตัวอย่างรวม
- Compile Arduino ผ่าน 29/29 ตัวอย่างและบทเรียน และทดสอบเสียง/ลำดับ Servo ร่วมกับเสียงผ่านบน Candidate ที่ตรวจรับ
- ยังไม่ยืนยันต้นเหตุที่ MG90S เสีย; ไม่ใช่ระบบป้องกัน Stall หรือกระแสเกิน

# 0.1.1

Maintenance release:
- เพิ่มบทเรียนบูรณาการบทที่ 11 และปรับขั้นตอนปรับเทียบเซนเซอร์ในบทที่ 05
- ปรับปรุงบทที่ 10–11 และเอกสาร Lesson Compatibility ให้สอดคล้องกับ API ที่มีอยู่
- ปรับ GitHub Actions ให้ Compile ทุกสเก็ตช์ใน examples/ และ lessons/
- เพิ่มสคริปต์ตรวจทะเบียน API และจำนวนไฟล์บทเรียน พร้อมเรียกใช้ใน GitHub Actions
- ไม่มีการเปลี่ยนแปลงชื่อ API หรือ signature ของฟังก์ชันสาธารณะจาก v0.1.0

# 0.1.0

รุ่นบทเรียนชุดแรก เพิ่มการควบคุม 2WD/4WD มอเตอร์ M1–M4 การชดเชยกำลัง ปุ่ม GP20/21 เซนเซอร์เส้น GP26/27 และเซอร์โว GP0–7 พร้อมสเก็ตช์ 13 ตัวอย่าง ทะเบียน v0.2.0 และ v0.3.0 เป็นขอบเขตการพัฒนารุ่นถัดไป
