// ─────────────────────────────────────────
//   BlueGrays · bluegrays.com
//   ESP32 HC-SR04 Ultrasonic Distance Sensor
// ─────────────────────────────────────────
// Triggers the HC-SR04 with a TRIG pulse, computes the distance (cm) from
// the ECHO time and shows it on a 16x2 I2C LCD every 0.2 s. If no echo
// comes back, the screen shows "Menzil disinda" (out of range).
//
// Pins:
//   GPIO 5  -> HC-SR04 TRIG
//   GPIO 18 -> HC-SR04 ECHO (via a voltage divider)
//   Divider: ECHO -> 1k -> GPIO 18 -> 2k -> GND
//   GPIO 21 -> LCD SDA, GPIO 22 -> LCD SCL
//   HC-SR04 and LCD VCC -> 5V (VIN), GND -> GND

#include <Wire.h>
#include <LiquidCrystal_I2C.h>

// Pin definitions
const int TRIG_PIN = 5;
const int ECHO_PIN = 18;   // Needs a 1k + 2k voltage divider

// LCD addr 0x27 or 0x3F
LiquidCrystal_I2C lcd(0x27, 16, 2);

const float SOUND_SPEED_CM_PER_US = 0.0343f;      // Speed of sound (cm/us)
const unsigned long PULSE_TIMEOUT_US = 30000UL;   // Echo timeout (~5 m)

void setup() {
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  digitalWrite(TRIG_PIN, LOW);

  // DevKit V1 default I2C pins
  Wire.begin(21, 22);

  lcd.init();
  lcd.backlight();

  // Splash screen 3 s
  lcd.setCursor(3, 0);
  lcd.print("BlueGrays");
  lcd.setCursor(1, 1);
  lcd.print("HC-SR04 v1.0");
  delay(3000);

  // Main screen
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Distance:");
}

// Reads the distance in cm, -1 on error
float readDistanceCm() {
  // A 10 us TRIG pulse starts a measurement
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  unsigned long duration = pulseIn(ECHO_PIN, HIGH, PULSE_TIMEOUT_US);
  if (duration == 0) return -1.0f;
  // Round trip, so divide by 2
  return (duration * SOUND_SPEED_CM_PER_US) / 2.0f;
}

void loop() {
  float distance = readDistanceCm();

  // Clear bottom row
  lcd.setCursor(0, 1);
  lcd.print("                ");
  lcd.setCursor(0, 1);

  if (distance < 0) {
    lcd.print("Out of range");
  } else {
    lcd.print(distance, 1);   // 1 decimal place
    lcd.print(" cm");
  }

  delay(200);
}
