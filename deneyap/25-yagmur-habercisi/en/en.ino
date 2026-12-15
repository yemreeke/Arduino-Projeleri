// ─────────────────────────────────────────
//   BlueGrays · bluegrays.com
//   Rain Alarm with the Deneyap Kart: a Bring-In-the-Laundry Warning at the First Drop with a Rain Sensor and a Buzzer
// ─────────────────────────────────────────
// When the first drop lands on the rain sensor plate, the value on A0
// falls. At startup the board measures the plate's dry value; when the
// value drops DROP_PERCENT percent below it, the buzzer beeps three times
// and the RGB LED turns blue: bring in the laundry! While it keeps raining
// it reminds you once a minute. The Serial Monitor (115200) shows the
// sensor value every two seconds.
//
// Pins:
//   A0 -> Rain module AO
//   3V3         -> Rain module VCC
//   GND         -> Rain module GND
//   D0          -> Buzzer +
//   GND         -> Buzzer -
//   D9 (RGBLED) -> Onboard RGB LED

const uint8_t PIN_RAIN = A0;
const uint8_t PIN_BUZZER = D0;

// ============ SETTINGS ============
const int DROP_PERCENT = 10;              // This drop from dry means rain (%)
const unsigned int BEEP_HZ = 2000;        // Alarm tone (Hz)
const unsigned long REMIND_MS = 60000;    // Reminder while it rains (ms)
const unsigned long READ_MS = 100;        // Time between readings (ms)
const unsigned long PRINT_MS = 2000;      // Serial print interval (ms)
const uint8_t MAX_LEVEL = 64;             // Max brightness (0-255)

int rainLevel = 0;                        // Below this it rains
int dryLevel = 0;                         // Above this it is dry again
bool raining = false;                     // Is it raining
unsigned long lastBeep = 0;               // Time of the last alarm
unsigned long lastPrint = 0;              // Time of the last Serial print

// Writes a colour to the board's LED. On the Deneyap Kart the red and green legs are the RX/TX pins
// of the Serial Port, so only the blue leg is used.
void setColor(uint8_t red, uint8_t green, uint8_t blue) {
#if defined(RGB_BUILTIN)
  rgbLedWrite(RGBLED, red, green, blue);
#elif defined(ARDUINO_DYDK)
  // On the Deneyap Kart the LED lights with LOW (common anode)
  uint8_t top = red > green ? red : green;
  analogWrite(LEDB, 255 - (blue > top ? blue : top));
#else
  analogWrite(LEDR, red);
  analogWrite(LEDG, green);
  analogWrite(LEDB, blue);
#endif
}

// The average of 8 readings from A0. The value falls as the plate gets wet.
int readRain() {
  long sum = 0;
  for (int i = 0; i < 8; i++) sum += analogRead(PIN_RAIN);
  return sum / 8;
}

// count short beeps: the buzzer sounds for 150 ms and stays quiet for 100 ms.
void beep(int count) {
  for (int i = 0; i < count; i++) {
    tone(PIN_BUZZER, BEEP_HZ);
    delay(150);
    noTone(PIN_BUZZER);
    delay(100);
  }
}

void setup() {
  Serial.begin(115200);
  setColor(0, 0, 0);                      // Start with the LED off

  // Calibration: with the plate dry, the average of 16 readings is the dry value. The rain level is
  // DROP_PERCENT below it, the dry level half as far below it (hysteresis).
  long sum = 0;
  for (int i = 0; i < 16; i++) {
    sum += readRain();
    delay(10);
  }
  int dryValue = sum / 16;
  rainLevel = dryValue * (100 - DROP_PERCENT) / 100;
  dryLevel = dryValue * (100 - DROP_PERCENT / 2) / 100;
  Serial.print("Dry value: ");
  Serial.println(dryValue);
}

void loop() {
  int value = readRain();

  if (!raining && value < rainLevel) {
    raining = true;
    Serial.println("It is raining, bring in the laundry!");
    setColor(0, 0, MAX_LEVEL);
    beep(3);
    lastBeep = millis();
  } else if (raining && value > dryLevel) {
    raining = false;
    Serial.println("The rain stopped");
    setColor(0, 0, 0);
  } else if (raining && millis() - lastBeep >= REMIND_MS) {
    beep(1);                              // Reminder
    lastBeep = millis();
  }

  if (millis() - lastPrint >= PRINT_MS) {
    lastPrint = millis();
    Serial.print("Sensor value: ");
    Serial.println(value);
  }
  delay(READ_MS);
}
