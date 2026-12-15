// ─────────────────────────────────────────
//   BlueGrays · bluegrays.com
//   Rainbow LED with the Deneyap Kart: Smooth Colour Fades and RGB Colour Mixing
// ─────────────────────────────────────────
// The RGB LED on the board fades smoothly from red to yellow, green, cyan,
// blue, magenta and back to red; one round takes 7.2 seconds. No extra
// parts are needed. The Serial Monitor (115200) shows the name of each
// main colour.
//
// Pins:
//   D9 (RGBLED) -> Onboard RGB LED

// ============ SETTINGS ============
const int BRIGHTNESS = 64;                // Maximum brightness (0-255)
const unsigned long STEP_MS = 20;         // Time between two colour steps (ms)

// The main colour at the start of each 60 degree slice.
const char *COLOR_NAMES[] = {
  "Red", "Yellow", "Green", "Cyan", "Blue", "Magenta"
};

int hue = 0;                              // Hue, 0-359 degrees

// Writes a colour to the board's LED. Boards with an addressable LED (like the 1A v2) use
// rgbLedWrite, boards with a three-leg RGB LED (Deneyap Kart, Mini) use a separate analogWrite for
// each leg. On the first Deneyap Kart the LED is common anode and lights with LOW, so the values
// are flipped (255 minus).
void setColor(uint8_t red, uint8_t green, uint8_t blue) {
#ifdef RGB_BUILTIN
  rgbLedWrite(RGBLED, red, green, blue);
#elif defined(ARDUINO_DYDK)
  analogWrite(LEDR, 255 - red);
  analogWrite(LEDG, 255 - green);
  analogWrite(LEDB, 255 - blue);
#else
  analogWrite(LEDR, red);
  analogWrite(LEDG, green);
  analogWrite(LEDB, blue);
#endif
}

// Hue (0-359) -> colour. In every 60 degrees one channel rises or falls while the others stay put.
void showHue(int h) {
  int rise = (h % 60) * BRIGHTNESS / 60;  // From 0 up to BRIGHTNESS
  int fall = BRIGHTNESS - rise;           // From BRIGHTNESS down to 0
  switch (h / 60) {
    case 0: setColor(BRIGHTNESS, rise, 0); break;   // Red -> yellow
    case 1: setColor(fall, BRIGHTNESS, 0); break;   // Yellow -> green
    case 2: setColor(0, BRIGHTNESS, rise); break;   // Green -> cyan
    case 3: setColor(0, fall, BRIGHTNESS); break;   // Cyan -> blue
    case 4: setColor(rise, 0, BRIGHTNESS); break;   // Blue -> magenta
    default: setColor(BRIGHTNESS, 0, fall); break;  // Magenta -> red
  }
}

void setup() {
  Serial.begin(115200);
  setColor(0, 0, 0);                      // Start with the LED off
}

void loop() {
  if (hue % 60 == 0) {
    Serial.println(COLOR_NAMES[hue / 60]);
  }
  showHue(hue);
  hue = (hue + 1) % 360;                  // After 359 comes 0
  delay(STEP_MS);
}
