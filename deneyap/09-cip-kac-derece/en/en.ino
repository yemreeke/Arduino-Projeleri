// ─────────────────────────────────────────
//   BlueGrays · bluegrays.com
//   How Hot Is the Chip? Deneyap Kart Processor Temperature as RGB LED Colour
// ─────────────────────────────────────────
// Reads the temperature sensor inside the board's processor chip and turns
// it into the colour of the RGB LED: blue when cold, purple as it warms
// up, red when hot. The Serial Monitor (115200) shows the chip temperature
// every second. This is not the room temperature but the chip's own,
// usually a few degrees higher. The sensor cannot be used on the classic
// ESP32 chip of the Deneyap Kart and Kart 1A.
//
// Pins:
//   D9 (RGBLED) -> Onboard RGB LED

// ============ SETTINGS ============
const float COLD_C = 25.0;                // Full blue at or below this
const float HOT_C = 45.0;                 // Full red at or above this
const uint8_t MAX_LEVEL = 64;             // Max brightness (0-255)
const unsigned long READ_MS = 1000;       // Time between readings (ms)

// Writes a colour to the board's LED. Boards with an addressable LED use rgbLedWrite, the Mini uses
// a separate analogWrite for each leg. On the Deneyap Kart the red and green legs share the RX/TX
// pins of the Serial Port, so only the blue leg is used.
void setColor(uint8_t red, uint8_t green, uint8_t blue) {
#if defined(RGB_BUILTIN)
  rgbLedWrite(RGBLED, red, green, blue);
#elif defined(ARDUINO_DYDK)
  // On the Deneyap Kart the LED lights with LOW (common anode)
  analogWrite(LEDB, 255 - (blue > red ? blue : red));
  (void)green;
#else
  analogWrite(LEDR, red);
  analogWrite(LEDG, green);
  analogWrite(LEDB, blue);
#endif
}

// Reads the chip temperature in degrees C. Returns NAN (not a number) on the classic ESP32 (Deneyap
// Kart, 1A), where the sensor cannot be used.
float readChipC() {
#if SOC_TEMP_SENSOR_SUPPORTED
  return temperatureRead();
#else
  return NAN;
#endif
}

void setup() {
  Serial.begin(115200);
  setColor(0, 0, 0);                      // Start with the LED off
}

void loop() {
  float chipC = readChipC();
  if (isnan(chipC)) {                     // No reading
    Serial.println("Chip temperature cannot be read");
    delay(5000);
    return;
  }

  Serial.print("Chip temperature (°C): ");
  Serial.println(chipC, 1);

  // Scale the temperature to 0-1: 0 at COLD_C, 1 at HOT_C. Values in between mix blue and red.
  float ratio = (chipC - COLD_C) / (HOT_C - COLD_C);
  ratio = constrain(ratio, 0.0, 1.0);
  uint8_t red = ratio * MAX_LEVEL;
  uint8_t blue = MAX_LEVEL - red;
  setColor(red, 0, blue);

  delay(READ_MS);
}
