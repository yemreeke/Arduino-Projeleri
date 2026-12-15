// ─────────────────────────────────────────
//   BlueGrays · bluegrays.com
//   Water-Me Plant Pot with the Deneyap Kart: an LED That Blinks When the Soil Dries, with a Soil Moisture Sensor and Calibration
// ─────────────────────────────────────────
// The soil moisture sensor measures the moisture of the soil in the pot
// through A0. The dry and wet calibration values turn the reading into a
// percentage. When the soil dries out the board's RGB LED blinks red;
// after watering it turns calm green. The Serial Monitor (115200) shows
// the raw value and the moisture percentage every two seconds.
//
// Pins:
//   A0 -> Soil moisture module AO
//   3V3         -> Soil moisture module VCC
//   GND         -> Soil moisture module GND
//   D9 (RGBLED) -> Onboard RGB LED

const uint8_t PIN_SOIL = A0;

// ============ SETTINGS ============
const int DRY_RAW = 3500;                 // Raw value with the probe in air
const int WET_RAW = 1500;                 // Raw value with the probe in water
const int THIRSTY_PERCENT = 30;           // Below this "water me"
const int OK_PERCENT = 40;                // Must pass this after watering
const uint8_t MAX_LEVEL = 64;             // Max brightness (0-255)
const unsigned long READ_MS = 2000;       // Time between readings (ms)
const unsigned long BLINK_MS = 300;       // Blink half period (ms)

bool thirsty = false;                     // Is the soil dry
bool blinkOn = false;                     // Is the LED lit while blinking
unsigned long lastRead = 0;               // Time of the last reading
unsigned long lastBlink = 0;              // Time of the last blink

// Writes a colour to the board's LED. On the Deneyap Kart the red and green legs are the RX/TX pins
// of the Serial Port, so only the blue leg is used and you see brightness, not colour.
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

// Averages 16 readings and turns them into a percentage with the calibration: DRY_RAW 0%, WET_RAW
// 100%.
int readMoisture() {
  long sum = 0;
  for (int i = 0; i < 16; i++) sum += analogRead(PIN_SOIL);
  int raw = sum / 16;
  Serial.print("Raw value: ");
  Serial.println(raw);
  int percent = map(raw, DRY_RAW, WET_RAW, 0, 100);
  return constrain(percent, 0, 100);
}

// Measures the moisture and updates the state. Hysteresis: it must drop below THIRSTY_PERCENT to be
// dry and pass OK_PERCENT to be fine again.
void checkSoil() {
  int percent = readMoisture();
  Serial.print("Soil moisture (percent): ");
  Serial.println(percent);
  if (!thirsty && percent < THIRSTY_PERCENT) {
    thirsty = true;
    Serial.println("The soil is dry, water me!");
  } else if (thirsty && percent > OK_PERCENT) {
    thirsty = false;
    Serial.println("Thank you, the soil is moist");
    setColor(0, MAX_LEVEL / 8, 0);        // Calm green
  }
}

void setup() {
  Serial.begin(115200);
  setColor(0, MAX_LEVEL / 8, 0);          // Start with calm green
  checkSoil();
}

void loop() {
  if (millis() - lastRead >= READ_MS) {
    lastRead = millis();
    checkSoil();
  }

  // While the soil is dry the LED turns on or off every BLINK_MS.
  if (thirsty && millis() - lastBlink >= BLINK_MS) {
    lastBlink = millis();
    blinkOn = !blinkOn;
    setColor(blinkOn ? MAX_LEVEL : 0, 0, 0);
  }
  delay(10);
}
