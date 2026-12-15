// ─────────────────────────────────────────
//   BlueGrays · bluegrays.com
//   Temperature and Humidity with DHT11
// ─────────────────────────────────────────
// The DHT11 sensor measures room temperature and humidity; the I2C LCD
// shows the temperature on the first line and the humidity on the second.
// The reading refreshes every 2 s. If a reading fails the screen shows
// "Sensor Error!".
//
// Pins:
//   D3 -> DHT11 data
//   (10k resistor between data and 5V, pull-up)
//   A4 -> LCD SDA
//   A5 -> LCD SCL
//   DHT11 and LCD: VCC to 5V, GND to GND

#include <LiquidCrystal_I2C.h>
#include <Wire.h>
#include <DHT.h>

#define DHTPIN 3        // DHT11 data pin
#define DHTTYPE DHT11   // Sensor type in use

LiquidCrystal_I2C lcd(0x27, 16, 2);   // I2C address 0x27, 16x2 LCD
DHT dht(DHTPIN, DHTTYPE);

void setup() {
  dht.begin();
  // Modern libraries prefer init() over begin()
  lcd.init();
  lcd.backlight();
}

void loop() {
  // Read humidity and temperature (C)
  float humidity = dht.readHumidity();
  float temperature = dht.readTemperature();

  // Check if readings failed
  if (isnan(humidity) || isnan(temperature)) {
    lcd.setCursor(0, 0);
    lcd.print("Sensor Error!   ");
    return;
  }

  // Line 1: temperature
  lcd.setCursor(0, 0);
  lcd.print("Temp: ");
  lcd.print(temperature);
  lcd.print((char)223); // Degree symbol (°)
  lcd.print("C   ");

  // Line 2: humidity
  lcd.setCursor(0, 1);
  lcd.print("Humidity: %");
  lcd.print((int)humidity);   // Print as a whole number (45)
  lcd.print("   "); // Trailing spaces to clear old data

  delay(2000); // DHT11 is slow, 2 seconds is more stable
}
