// ─────────────────────────────────────────
//   BlueGrays · bluegrays.com
//   Potentiometer Colour Wheel with the Deneyap Kart: Turn the Knob, Change the RGB LED Colour
// ─────────────────────────────────────────
// The middle leg of the potentiometer goes to A0. As you turn the knob the
// board's RGB LED travels around the colour wheel from red to yellow,
// green, blue, magenta and back to red. The Serial Monitor (115200) shows
// the chosen hue in degrees.
//
// Pins:
//   A0 -> Potentiometer middle leg
//   3V3         -> Potentiometer one end
//   GND         -> Potentiometer other end
//   D9 (RGBLED) -> Onboard RGB LED

const uint8_t PIN_POT = A0;

// ============ SETTINGS ============
const int BRIGHTNESS = 64;                // Maximum brightness (0-255)
const int DEAD_BAND = 3;                  // Ignore hue changes smaller than this
const unsigned long READ_MS = 50;         // Time between readings (ms)

int shownHue = -100;                      // Hue on the LED, -100 none yet

// Writes a colour to the board's LED. On the first Deneyap Kart the LED is common anode and lights
// with LOW; its red and green legs are also the RX/TX pins, so Serial text may stop on that board.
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
  // The average of 8 readings reduces jitter. The 0-4095 value is turned into 0-359 degrees.
  long sum = 0;
  for (int i = 0; i < 8; i++) sum += analogRead(PIN_POT);
  int hue = map(sum / 8, 0, 4095, 0, 359);

  // Update the LED and the Serial Port only when the hue changes by DEAD_BAND or more.
  if (abs(hue - shownHue) >= DEAD_BAND) {
    shownHue = hue;
    showHue(hue);
    Serial.print("Hue (degrees): ");
    Serial.println(hue);
  }
  delay(READ_MS);
}
