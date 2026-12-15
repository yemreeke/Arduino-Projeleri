// ─────────────────────────────────────────
//   BlueGrays · bluegrays.com
//   DHT11 İle Sıcaklık Ve Nem
// ─────────────────────────────────────────
// DHT11 sensörü ortam sıcaklığını ve nemini ölçer, I2C LCD ekranın ilk
// satırında sıcaklık, ikinci satırında nem gösterilir. Okuma 2 sn'de bir
// yenilenir. Okuma başarısız olursa ekranda "Sensor Error!" yazar.
//
// Pinler:
//   D3 -> DHT11 veri
//   (veri ile 5V arasında 10k direnç, pull-up)
//   A4 -> LCD SDA
//   A5 -> LCD SCL
//   DHT11 ve LCD: VCC -> 5V, GND -> GND

#include <LiquidCrystal_I2C.h>
#include <Wire.h>
#include <DHT.h>

#define DHTPIN 3        // DHT11 veri pini
#define DHTTYPE DHT11   // Kullanılan sensör tipi

LiquidCrystal_I2C lcd(0x27, 16, 2);   // I2C adresi 0x27, 16x2 LCD
DHT dht(DHTPIN, DHTTYPE);

void setup() {
  dht.begin();
  // Yeni kütüphaneler begin() yerine init() ister
  lcd.init();
  lcd.backlight();
}

void loop() {
  // Nem ve sıcaklığı (C) oku
  float humidity = dht.readHumidity();
  float temperature = dht.readTemperature();

  // Okuma başarısız mı?
  if (isnan(humidity) || isnan(temperature)) {
    lcd.setCursor(0, 0);
    lcd.print("Sensor Error!   ");
    return;
  }

  // 1. satır: sıcaklık
  lcd.setCursor(0, 0);
  lcd.print("Temp: ");
  lcd.print(temperature);
  lcd.print((char)223); // Derece işareti (°)
  lcd.print("C   ");

  // 2. satır: nem
  lcd.setCursor(0, 1);
  lcd.print("Humidity: %");
  lcd.print((int)humidity);   // Tam sayı olarak yaz (45)
  lcd.print("   "); // Eski rakamları silen boşluklar

  delay(2000); // DHT11 yavaş, 2 sn daha kararlı
}
