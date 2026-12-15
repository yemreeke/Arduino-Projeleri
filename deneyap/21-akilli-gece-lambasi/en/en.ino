// ─────────────────────────────────────────
//   BlueGrays · bluegrays.com
//   Smart Night Lamp with the Deneyap Kart: an LED That Fades On in the Dark with an LDR Module
// ─────────────────────────────────────────
// The LDR light sensor module measures how dark it is through A0. When the
// room gets dark the board's RGB LED slowly lights up in warm white and
// slowly fades when it gets bright again. Two separate thresholds
// (hysteresis) keep the lamp from flickering at dusk. The Serial Monitor
// (115200) shows the darkness value every two seconds.
//
// Pins:
//   A0 -> LDR module AO
//   3V3         -> LDR module VCC
//   GND         -> LDR module GND
//   D9 (RGBLED) -> Onboard RGB LED (lamp)

const uint8_t PIN_LDR = A0;

// ============ SETTINGS ============
const bool DARK_IS_HIGH = true;           // true if AO rises in the dark
const int ON_LEVEL = 2800;                // Turns on above this darkness
const int OFF_LEVEL = 2300;               // Turns off below this darkness
const int MAX_LEVEL = 64;                 // Lamp brightness (0-255)
const unsigned long STEP_MS = 20;         // Time between brightness steps (ms)
const unsigned long PRINT_MS = 2000;      // Serial print interval (ms)

bool lampOn = false;                      // Should the lamp be on
int level = 0;                            // Current brightness
unsigned long lastPrint = 0;              // Time of the last Serial print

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

// Averages 8 readings from A0. Returns a number (0-4095) that grows as it gets darker.
int readDarkness() {
  long sum = 0;
  for (int i = 0; i < 8; i++) sum += analogRead(PIN_LDR);
  int value = sum / 8;
  return DARK_IS_HIGH ? value : 4095 - value;
}

void setup() {
  Serial.begin(115200);
  setColor(0, 0, 0);                      // Start with the LED off
  Serial.println("Night lamp ready");
}

void loop() {
  int darkness = readDarkness();

  // Hysteresis: it must pass ON_LEVEL to turn on and drop below OFF_LEVEL to turn off. In between
  // the lamp stays as it is.
  if (!lampOn && darkness > ON_LEVEL) {
    lampOn = true;
    Serial.println("It got dark, lamp on");
  } else if (lampOn && darkness < OFF_LEVEL) {
    lampOn = false;
    Serial.println("It got bright, lamp off");
  }

  // Move the brightness 1 step toward the target each time: fading in or out takes about 1.3 s.
  int target = lampOn ? MAX_LEVEL : 0;
  if (level != target) {
    level += level < target ? 1 : -1;
    setColor(level, level * 3 / 4, level / 4);   // Warm white
  }

  if (millis() - lastPrint >= PRINT_MS) {
    lastPrint = millis();
    Serial.print("Darkness (0-4095): ");
    Serial.println(darkness);
  }
  delay(STEP_MS);
}
