#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include "DHT.h"

// กำหนดค่าสำหรับจอ LCD 16x4
LiquidCrystal_I2C lcd(0x27, 16, 4); 

#define DHTPIN 3
//----------------------------------------Sensors------------------------
#define DHTTYPE DHT11
#define MQ135 A0
#define Flame_Sen 2
#define MQ2 4

// --- แก้ไข: แยกชุด Output ทั้งหมด ---

// ชุดที่ 1: สำหรับ Flame Sensor
#define Buzzer_Flame 10
#define Red_Flame 9
#define Green_Flame 8

// ชุดที่ 2: สำหรับ Air Quality (MQ-2, MQ-135, Temp)
#define Buzzer_Air 13
#define Red_Air 12
#define Green_Air 11

//--------------------------------------------------------------------
int MQ2_output;
int F_output;
int Gas_Sensor;

DHT dht(DHTPIN, DHTTYPE);

void setup() {
  Serial.begin(9600);
  dht.begin();
  
  lcd.init();                      
  lcd.backlight();
  lcd.setCursor(2, 0);
  lcd.print("Air Quality");
  lcd.setCursor(1, 1);
  lcd.print("Monitoring Box");
  lcd.setCursor(4, 3);
  lcd.print("Starting...");
  delay(2000);
  lcd.clear();

  // ตั้งค่า pinMode ของเซ็นเซอร์เป็น INPUT
  pinMode(MQ135, INPUT);
  pinMode(Flame_Sen, INPUT);
  pinMode(MQ2, INPUT);
  
  // --- แก้ไข: ตั้งค่า pinMode ของอุปกรณ์ Output ทั้ง 2 ชุด ---
  pinMode(Buzzer_Flame, OUTPUT);
  pinMode(Red_Flame, OUTPUT);
  pinMode(Green_Flame, OUTPUT);

  pinMode(Buzzer_Air, OUTPUT);
  pinMode(Red_Air, OUTPUT);
  pinMode(Green_Air, OUTPUT);
}

void loop() {
  // 1. อ่านค่าจากเซ็นเซอร์
  Gas_Sensor = analogRead(MQ135);
  Gas_Sensor = map(Gas_Sensor, 0, 1023, 0, 100);
  F_output = digitalRead(Flame_Sen);
  MQ2_output = digitalRead(MQ2);
  float h = dht.readHumidity();
  float t = dht.readTemperature();

  if (isnan(h) || isnan(t)) {
    Serial.println(F("Failed to read from DHT sensor!"));
    lcd.setCursor(0,0); lcd.print("DHT Sensor Err");
    return;
  }

  // 2. แสดงข้อมูลหลักบนจอ LCD
  lcd.setCursor(0, 0); lcd.print("Temp: "); lcd.print(t, 1); lcd.print(" C   "); 
  lcd.setCursor(0, 1); lcd.print("Humi: "); lcd.print(h, 1); lcd.print(" %   ");
  lcd.setCursor(0, 2); lcd.print("Air : "); lcd.print(Gas_Sensor); lcd.print(" %   ");

  // 3. ตรรกะการแจ้งเตือน (แยกส่วนกันโดยสมบูรณ์)

  // ส่วนที่ 1: ตรวจสอบและควบคุมชุด Flame Sensor
  if (F_output == HIGH) {
    digitalWrite(Buzzer_Flame, HIGH);
    digitalWrite(Red_Flame, HIGH);
    digitalWrite(Green_Flame, LOW);
  } else {
    digitalWrite(Buzzer_Flame, LOW);
    digitalWrite(Red_Flame, LOW);
    digitalWrite(Green_Flame, HIGH);
  }

  // ส่วนที่ 2: ตรวจสอบและควบคุมชุด Air Quality
  if (MQ2_output == HIGH || Gas_Sensor > 50 || t > 36.0) {
    digitalWrite(Buzzer_Air, HIGH);
    digitalWrite(Red_Air, HIGH);
    digitalWrite(Green_Air, LOW);
  } else {
    digitalWrite(Buzzer_Air, LOW);
    digitalWrite(Red_Air, LOW);
    digitalWrite(Green_Air, HIGH);
  }

  // 4. แสดงสถานะสรุปบนจอ LCD
  lcd.setCursor(0, 3);
  lcd.print("F:");
  if(F_output == HIGH) { lcd.print("DG "); } else { lcd.print("OK "); }
  
  lcd.print(" Gas:");
  if(MQ2_output == HIGH || Gas_Sensor > 50 || t > 36.0) { lcd.print("DG "); } else { lcd.print("OK "); }
  lcd.print("     ");

  // --- 5. แก้ไข: รายงานสถานะและข้อมูลทั้งหมดใน Serial Monitor ---

  // แสดงค่าตัวเลขของเซ็นเซอร์ก่อนเสมอ
  Serial.print("Temp: "); Serial.print(t);
  Serial.print(" C, Humi: "); Serial.print(h);
  Serial.print(" %, Air: "); Serial.print(Gas_Sensor);
  Serial.println(" %");

  // ตรวจสอบและแสดงข้อความเตือน (ถ้ามี)
  if (F_output == HIGH) {
    Serial.println(">> Fire Detected Please take action");
  }
  if (MQ2_output == HIGH) {
    Serial.println(">> High Gas Level Detected! Please Take Action");
  }
  
  // เพิ่มการแจ้งเตือนสำหรับเงื่อนไขอื่นๆ ด้วย
  if (t > 36.0) {
      Serial.println(">> High Temperature Detected!");
  }
  if (Gas_Sensor > 50) {
      Serial.println(">> Smoke Detected Please Take Action");
  }
  
  // เพิ่มเส้นคั่นเพื่อให้อ่านง่าย
  Serial.println("----------------------------------------");


  delay(1000);
}