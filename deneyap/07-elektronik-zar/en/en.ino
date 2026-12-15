// ─────────────────────────────────────────
//   BlueGrays · bluegrays.com
//   Electronic Dice with the Deneyap Kart: Press the Button, the LED Shows the Number
// ─────────────────────────────────────────
// Press the button on the board to roll the dice: the LED flickers fast
// first, then a random number from 1 to 6 comes up and the LED blinks that
// many times. No extra parts are needed. The Serial Monitor (115200) shows
// the number.
//
// Pins:
//   D15 (GPKEY) -> Onboard button, LOW when pressed
//   D9 (RGBLED) -> Onboard RGB LED

const uint8_t PIN_BUTTON = GPKEY;
const uint8_t PIN_LED = LED_BUILTIN;
// On the Deneyap Kart the LED lights with LOW (common anode)
#ifdef ARDUINO_DYDK
const uint8_t LED_ON = LOW;
const uint8_t LED_OFF = HIGH;
#else
const uint8_t LED_ON = HIGH;
const uint8_t LED_OFF = LOW;
#endif

// ============ SETTINGS ============
const unsigned long BLINK_ON_MS = 400;    // On time while counting (ms)
const unsigned long BLINK_OFF_MS = 400;   // Off time while counting (ms)
const int ROLL_FLICKERS = 8;              // Flickers while rolling
const unsigned long FLICKER_MS = 50;      // Half of one flicker (ms)
const unsigned long PAUSE_MS = 1000;      // Pause before counting (ms)
const unsigned long DEBOUNCE_MS = 50;     // Debounce time (ms)

// Rolls the dice: the LED flickers first (the dice is rolling), then a number from 1 to 6 is picked
// and the LED blinks that many times. random(1, 7) gives 1 to 6, 7 is not included.
void rollDice() {
  for (int i = 0; i < ROLL_FLICKERS; i++) {
    digitalWrite(PIN_LED, LED_ON);
    delay(FLICKER_MS);
    digitalWrite(PIN_LED, LED_OFF);
    delay(FLICKER_MS);
  }
  delay(PAUSE_MS);

  int value = random(1, 7);
  Serial.print("Dice: ");
  Serial.println(value);

  for (int i = 0; i < value; i++) {       // Blink as many times as the number
    digitalWrite(PIN_LED, LED_ON);
    delay(BLINK_ON_MS);
    digitalWrite(PIN_LED, LED_OFF);
    delay(BLINK_OFF_MS);
  }
}

void setup() {
  Serial.begin(115200);
  pinMode(PIN_BUTTON, INPUT_PULLUP);      // HIGH while not pressed
  pinMode(PIN_LED, OUTPUT);
  digitalWrite(PIN_LED, LED_OFF);         // Start with the LED off
  Serial.println("Press the button to roll the dice");
}

void loop() {
  if (digitalRead(PIN_BUTTON) == LOW) {   // LOW = pressed
    delay(DEBOUNCE_MS);                   // Wait out the bounce
    if (digitalRead(PIN_BUTTON) == LOW) {
      rollDice();
      // Wait until the button is released, so holding it does not roll a second time.
      while (digitalRead(PIN_BUTTON) == LOW) {
        delay(10);
      }
      delay(DEBOUNCE_MS);
    }
  }
}
