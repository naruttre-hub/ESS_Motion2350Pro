/*
  บทที่ 05: อ่านค่า Analog จากเซนเซอร์เส้น GP26 และ GP27

  ขั้นตอนปรับเทียบเพื่อใช้ต่อในบทที่ 09–11:
  1. เปิด Serial Monitor ที่ 115200 baud
  2. วางเซนเซอร์ซ้าย/ขวาบนพื้นสีขาว จดค่าทั้งสองช่อง
  3. วางเซนเซอร์บนเส้นสีดำ จดค่าทั้งสองช่องอีกครั้ง
  4. เลือก threshold ของแต่ละข้างให้อยู่ระหว่างค่าพื้นขาวกับพื้นดำ
  5. เปรียบเทียบค่าดำกับค่าขาว: ถ้าค่าดำต่ำกว่า ให้ใช้ blackIsLow = true
     ถ้าค่าดำสูงกว่า ให้ใช้ blackIsLow = false
  6. นำ threshold และทิศทางที่วัดได้ไปกรอกในบทที่ 09–11

  หมายเหตุ:
  - ค่า ADC 12 บิต มีช่วง 0–4095
  - อย่าคัดลอก threshold จากตัวอย่างของผู้อื่น ต้องวัดกับหุ่นยนต์จริง
  - บทนี้ใช้ analogRead() โดยตรงเพื่อให้นักเรียนเข้าใจ ADC ก่อน
    บทที่ 10–11 จึงเปลี่ยนมาใช้ lineReadLeft()/lineReadRight()
    ซึ่งเป็น API ของ ESS_Motion2350Pro ที่อ่าน GP26/GP27 ให้แล้ว
*/
const int leftSensorPin = 26;
const int rightSensorPin = 27;

void setup() {
  Serial.begin(115200);
  analogReadResolution(12);
}

void loop() {
  const int leftValue = analogRead(leftSensorPin);
  const int rightValue = analogRead(rightSensorPin);

  Serial.print("GP26 ซ้าย = ");
  Serial.print(leftValue);
  Serial.print("    GP27 ขวา = ");
  Serial.println(rightValue);

  delay(250);
}
