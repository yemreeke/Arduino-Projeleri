// ─────────────────────────────────────────
//   BlueGrays · bluegrays.com
//   ESP32 DHT22 Sıcaklık ve Nem (LCD Ekranlı)
// ─────────────────────────────────────────
// DHT22 sensöründen 2 sn'de bir sıcaklık ve nem okunur, 16x2 I2C LCD'ye
// yazılır. Okuma başarısız olursa ekranda kablo ve pull-up uyarısı
// görünür.
//
// Pinler:
//   GPIO 4  -> DHT22 DATA
//   10k pull-up DATA ile VCC arasında
//   GPIO 21 -> LCD SDA, GPIO 22 -> LCD SCL
//   DHT22 VCC -> 3V3, LCD VCC -> 5V (VIN)
//   Tüm GND'ler ortak

#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <DHT.h>

// Pin tanımları
const int DHT_PIN = 4;
#define DHT_TYPE DHT22

DHT dht(DHT_PIN, DHT_TYPE);

// LCD adresi 0x27, bazen 0x3F
LiquidCrystal_I2C lcd(0x27, 16, 2);

// DHT22 en az 2 sn arayla okunur
const unsigned long READ_INTERVAL = 2000;
unsigned long lastRead = 0;

void setup() {
  // DevKit V1 varsayılan I2C pinleri: SDA=21, SCL=22
  Wire.begin(21, 22);
  lcd.init();
  lcd.backlight();

  // Açılış ekranı 3 sn
  lcd.setCursor(3, 0);
  lcd.print("BlueGrays");
  lcd.setCursor(3, 1);
  lcd.print("DHT22 v1.0");
  delay(3000);
  lcd.clear();

  dht.begin();
}

void loop() {
  // 2 sn'de bir oku, delay() kullanmadan
  if (millis() - lastRead >= READ_INTERVAL) {
    lastRead = millis();

    float h = dht.readHumidity();
    float t = dht.readTemperature();

    lcd.clear();

    // NaN = kablo/pullup sorunu
    if (isnan(h) || isnan(t)) {
      lcd.setCursor(0, 0);
      lcd.print("Sensor okunamadi");
      lcd.setCursor(0, 1);
      lcd.print("Kablo+10k pullup");
    } else {
      // Sıcaklık
      lcd.setCursor(0, 0);
      lcd.print("Sicaklik:");
      lcd.print(t, 1);
      lcd.print("C");
      // Nem, DHT22 ondalıklı verir
      lcd.setCursor(0, 1);
      lcd.print("Nem     :");
      lcd.print(h, 1);
      lcd.print("%");
    }
  }
}
