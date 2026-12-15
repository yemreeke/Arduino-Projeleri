// ─────────────────────────────────────────
//   BlueGrays · bluegrays.com
//   ESP32 DHT22 Temperature and Humidity (with LCD Display)
// ─────────────────────────────────────────
// Reads temperature and humidity from the DHT22 every 2 s and shows them
// on a 16x2 I2C LCD. If a reading fails, the screen shows a wiring and
// pull-up warning.
//
// Pins:
//   GPIO 4  -> DHT22 DATA
//   10k pull-up between DATA and VCC
//   GPIO 21 -> LCD SDA, GPIO 22 -> LCD SCL
//   DHT22 VCC -> 3V3, LCD VCC -> 5V (VIN)
//   All GNDs common

#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <DHT.h>

// Pin definitions
const int DHT_PIN = 4;
#define DHT_TYPE DHT22

DHT dht(DHT_PIN, DHT_TYPE);

// LCD addr 0x27 or 0x3F
LiquidCrystal_I2C lcd(0x27, 16, 2);

// DHT22 needs at least 2 s between reads
const unsigned long READ_INTERVAL = 2000;
unsigned long lastRead = 0;

void setup() {
  // DevKit V1 default I2C pins
  Wire.begin(21, 22);
  lcd.init();
  lcd.backlight();

  // Splash screen 3 s
  lcd.setCursor(3, 0);
  lcd.print("BlueGrays");
  lcd.setCursor(3, 1);
  lcd.print("DHT22 v1.0");
  delay(3000);
  lcd.clear();

  dht.begin();
}

void loop() {
  // Read every 2 s without delay()
  if (millis() - lastRead >= READ_INTERVAL) {
    lastRead = millis();

    float h = dht.readHumidity();
    float t = dht.readTemperature();

    lcd.clear();

    // NaN = wiring/pullup issue
    if (isnan(h) || isnan(t)) {
      lcd.setCursor(0, 0);
      lcd.print("Sensor read fail");
      lcd.setCursor(0, 1);
      lcd.print("Wire+10k pullup");
    } else {
      // Temperature
      lcd.setCursor(0, 0);
      lcd.print("Temp.   :");
      lcd.print(t, 1);
      lcd.print("C");
      // Humidity, DHT22 gives decimals
      lcd.setCursor(0, 1);
      lcd.print("Humidity:");
      lcd.print(h, 1);
      lcd.print("%");
    }
  }
}
