// ─────────────────────────────────────────
//   BlueGrays · bluegrays.com
//   Blink an LED with the Deneyap Kart: First Program with the Onboard RGB LED
// ─────────────────────────────────────────
// The LED on the Deneyap Kart turns on for 1 second, off for 1 second, and
// repeats this forever. No extra parts are needed, just the USB cable. The
// Serial Monitor (115200) shows every time the LED turns on and off.
//
// Pins:
//   D9 (RGBLED) -> Onboard RGB LED

// LED_BUILTIN is the pin of the LED on the selected board. On the 1A v2 it is the addressable RGB
// LED, which lights white when you write LED_ON. The same code runs unchanged on all 7 Deneyap
// boards.
const uint8_t PIN_LED = LED_BUILTIN;

// On the first Deneyap Kart the RGB LED is common anode and lights with LOW; on the other boards
// HIGH lights it.
#ifdef ARDUINO_DYDK
const uint8_t LED_ON = LOW;
const uint8_t LED_OFF = HIGH;
#else
const uint8_t LED_ON = HIGH;
const uint8_t LED_OFF = LOW;
#endif

// ============ SETTINGS ============
const unsigned long ON_MS = 1000;         // Time on (ms)
const unsigned long OFF_MS = 1000;        // Time off (ms)

void setup() {
  Serial.begin(115200);
  pinMode(PIN_LED, OUTPUT);
  digitalWrite(PIN_LED, LED_OFF);         // Start with the LED off
}

void loop() {
  digitalWrite(PIN_LED, LED_ON);          // Turn the LED on
  Serial.println("LED ON");
  delay(ON_MS);

  digitalWrite(PIN_LED, LED_OFF);         // Turn the LED off
  Serial.println("LED OFF");
  delay(OFF_MS);
}
