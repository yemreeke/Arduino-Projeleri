// ─────────────────────────────────────────
//   BlueGrays · bluegrays.com
//   ESP8266 First Program with the Onboard LED: Slow Blink and Heartbeat on a NodeMCU
// ─────────────────────────────────────────
// The blue LED on the NodeMCU first blinks slowly three times, then beats
// four times like a heart with a double flash, and starts over. No extra
// parts are needed, just the USB cable. The Serial Monitor (115200) shows
// which part is running.
//
// Pins:
//   D4 (GPIO2) -> Onboard blue LED

// The onboard LED is inverted: writing LOW turns it on, HIGH turns it off. The names LED_ON and
// LED_OFF keep that from getting confusing.
const uint8_t PIN_LED = LED_BUILTIN;      // GPIO2, labelled D4 on board
const uint8_t LED_ON = LOW;
const uint8_t LED_OFF = HIGH;

// ============ SETTINGS ============
const int SLOW_BLINKS = 3;                // Number of slow blinks
const unsigned long SLOW_MS = 500;        // On time and off time (ms)
const int HEARTBEATS = 4;                 // Number of heartbeats
const unsigned long BEAT_MS = 100;        // Length of one beat (ms)
const unsigned long BEAT_GAP_MS = 150;    // Gap between the two beats (ms)
const unsigned long BEAT_REST_MS = 650;   // Rest between heartbeats (ms)

// Turns the LED on for onMs, then off for offMs.
void flash(unsigned long onMs, unsigned long offMs) {
  digitalWrite(PIN_LED, LED_ON);
  delay(onMs);
  digitalWrite(PIN_LED, LED_OFF);
  delay(offMs);
}

void setup() {
  Serial.begin(115200);
  pinMode(PIN_LED, OUTPUT);
  digitalWrite(PIN_LED, LED_OFF);         // Start with the LED off
  Serial.println();
  Serial.println("ESP8266 is ready");
}

void loop() {
  Serial.println("Slow blink");
  for (int i = 0; i < SLOW_BLINKS; i++) {
    flash(SLOW_MS, SLOW_MS);
  }

  // Heartbeat: two short beats, then a longer rest.
  Serial.println("Heartbeat");
  for (int i = 0; i < HEARTBEATS; i++) {
    flash(BEAT_MS, BEAT_GAP_MS);
    flash(BEAT_MS, BEAT_REST_MS);
  }
}
