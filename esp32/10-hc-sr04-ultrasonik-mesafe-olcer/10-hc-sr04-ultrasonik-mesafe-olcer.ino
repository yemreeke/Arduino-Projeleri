// ─────────────────────────────────────────
//   BlueGrays · bluegrays.com
//   ESP32 HC-SR04 Ultrasonik Mesafe Ölçer
// ─────────────────────────────────────────
// HC-SR04 sensörü TRIG darbesiyle tetiklenir, ECHO süresinden mesafe (cm)
// hesaplanır ve 16x2 I2C LCD'ye 0.2 sn'de bir yazılır. Yankı gelmezse
// ekranda "Menzil dışında" görünür.
//
// Pinler:
//   GPIO 5  -> HC-SR04 TRIG
//   GPIO 18 -> HC-SR04 ECHO (gerilim bölücü ile)
//   Bölücü: ECHO -> 1k -> GPIO 18 -> 2k -> GND
//   GPIO 21 -> LCD SDA, GPIO 22 -> LCD SCL
//   HC-SR04 ve LCD VCC -> 5V (VIN), GND -> GND

#include <Wire.h>
#include <LiquidCrystal_I2C.h>

// Pin tanımları
const int TRIG_PIN = 5;
const int ECHO_PIN = 18;   // 1k + 2k bölücü şart

// LCD adresi 0x27, bazen 0x3F
LiquidCrystal_I2C lcd(0x27, 16, 2);

const float SOUND_SPEED_CM_PER_US = 0.0343f;      // Ses hızı (cm/us)
const unsigned long PULSE_TIMEOUT_US = 30000UL;   // Yankı zaman aşımı (~5 m)

void setup() {
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  digitalWrite(TRIG_PIN, LOW);

  // DevKit V1 varsayılan I2C pinleri: SDA=21, SCL=22
  Wire.begin(21, 22);

  lcd.init();
  lcd.backlight();

  // Açılış ekranı 3 sn
  lcd.setCursor(3, 0);
  lcd.print("BlueGrays");
  lcd.setCursor(1, 1);
  lcd.print("HC-SR04 v1.0");
  delay(3000);

  // Ana ekran
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Mesafe:");
}

// Mesafeyi cm olarak okur, hatada -1
float readDistanceCm() {
  // 10 us TRIG darbesi ölçümü başlatır
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  unsigned long duration = pulseIn(ECHO_PIN, HIGH, PULSE_TIMEOUT_US);
  if (duration == 0) return -1.0f;
  // Ses gidip dönüyor, yol 2'ye bölünür
  return (duration * SOUND_SPEED_CM_PER_US) / 2.0f;
}

void loop() {
  float distance = readDistanceCm();

  // Alt satırı temizle
  lcd.setCursor(0, 1);
  lcd.print("                ");
  lcd.setCursor(0, 1);

  if (distance < 0) {
    lcd.print("Menzil disinda");
  } else {
    lcd.print(distance, 1);   // 1 ondalık basamak
    lcd.print(" cm");
  }

  delay(200);
}
