// ─────────────────────────────────────────
//   BlueGrays · bluegrays.com
//   ESP32 Built-in LED Blink
// ─────────────────────────────────────────
// Blinks the built-in LED on the ESP32 DevKit V1 board every 1 s. No
// external components are needed.
//
// Pins:
//   GPIO 2 -> Built-in LED (on the board)

const int BUILTIN_LED_PIN = 2;   // Built-in LED on the DevKit V1

void setup() {
  pinMode(BUILTIN_LED_PIN, OUTPUT);
}

void loop() {
  digitalWrite(BUILTIN_LED_PIN, HIGH);  // Turn the LED on
  delay(1000);                          // Wait 1 s
  digitalWrite(BUILTIN_LED_PIN, LOW);   // Turn the LED off
  delay(1000);
}
