// ─────────────────────────────────────────
//   BlueGrays · bluegrays.com
//   mBot Night Light: LEDs That Turn On in the Dark with the Light Sensor
// ─────────────────────────────────────────
// The light sensor on the mBot's board measures the ambient light. When it
// gets dark the two RGB LEDs light up warm white; when it gets bright they
// go off. No extra parts are needed.
//
// Pins:
//   D13 (PORT_7) -> 2 onboard RGB LEDs
//   A6 (PORT_6) -> Onboard light sensor

#include <MeMCore.h>

const uint8_t LED_COUNT = 2;              // Number of LEDs on the board
const uint8_t ALL_LEDS = 0;               // Number 0 picks both LEDs

// ============ SETTINGS ============
const int DARK_LIMIT = 300;               // Below this value the lamp turns on
const int BRIGHT_LIMIT = 450;             // Above this value the lamp turns off
const unsigned long READ_MS = 100;        // Time between readings (ms)
// The lamp color: red, green and blue (0-255). These values give a warm white.
const uint8_t LAMP_RED = 60;
const uint8_t LAMP_GREEN = 40;
const uint8_t LAMP_BLUE = 12;

MeRGBLed led(PORT_7, LED_COUNT);
MeLightSensor lightSensor(PORT_6);
bool lampOn = false;                      // Is the lamp on right now

// Turns the lamp on or off and remembers the state.
void setLamp(bool on) {
  if (on) {
    led.setColor(ALL_LEDS, LAMP_RED, LAMP_GREEN, LAMP_BLUE);
  } else {
    led.setColor(ALL_LEDS, 0, 0, 0);
  }
  led.show();
  lampOn = on;
}

void setup() {
  Serial.begin(9600);
  setLamp(false);                         // Start with the lamp off
}

void loop() {
  int light = lightSensor.read();         // 0 dark, 1023 very bright
  Serial.println(light);
  // While off, the lamp turns on only below the dark limit; while on, it turns off only above the
  // bright limit.
  if (!lampOn && light < DARK_LIMIT) {
    setLamp(true);
  } else if (lampOn && light > BRIGHT_LIMIT) {
    setLamp(false);
  }
  delay(READ_MS);
}
