// ─────────────────────────────────────────
//   BlueGrays · bluegrays.com
//   Secret Knock Code with the Deneyap Kart: A Rhythm Lock with Short and Long Presses
// ─────────────────────────────────────────
// Press the board's button in a rhythm: short and long presses make a
// code. The default code is short, short, long. If you do not press for
// 1.5 seconds the code ends and is checked: if it is right the LED is
// green for 2 seconds, if it is wrong it blinks red fast. The Serial
// Monitor (115200) shows every press and the result.
//
// Pins:
//   D15 (GPKEY) -> Onboard button, LOW when pressed
//   D9 (RGBLED) -> Onboard RGB LED

const uint8_t PIN_BUTTON = GPKEY;

// ============ SETTINGS ============
const char SECRET_CODE[] = "SSL";         // S = short, L = long
const unsigned long LONG_MS = 400;        // Long press from this time (ms)
const unsigned long END_MS = 1500;        // Silence that ends the code (ms)
const unsigned long RESULT_MS = 2000;     // How long the result shows (ms)
const unsigned long DEBOUNCE_MS = 50;     // Debounce time (ms)
const int MAX_KNOCKS = 8;                 // Most presses

char entered[MAX_KNOCKS + 1];             // The rhythm entered
int knockCount = 0;                       // Presses entered
unsigned long pressStartMs = 0;           // When the press started
unsigned long lastReleaseMs = 0;          // Last release time
unsigned long resultStartMs = 0;          // When the result started
int result = 0;                           // 0 none, 1 right, 2 wrong
int lastReading = HIGH;                   // Last raw reading
int buttonState = HIGH;                   // Debounced state
unsigned long lastChangeMs = 0;           // When the reading last changed
int ledColor = -1;                        // Colour last written to the LED

// Writes a colour to the board's LED. Boards with an addressable LED use rgbLedWrite, the Mini uses
// a separate analogWrite for each leg. On the Deneyap Kart the red and green legs share the RX/TX
// pins of the Serial Port, so only the blue leg is used.
void setColor(uint8_t red, uint8_t green, uint8_t blue) {
#if defined(RGB_BUILTIN)
  rgbLedWrite(RGBLED, red, green, blue);
#elif defined(ARDUINO_DYDK)
  // On the Deneyap Kart the LED lights with LOW (common anode)
  uint8_t level = red > green ? red : green;
  analogWrite(LEDB, 255 - (blue > level ? blue : level));
#else
  analogWrite(LEDR, red);
  analogWrite(LEDG, green);
  analogWrite(LEDB, blue);
#endif
}

// Lights the LED: 0 off, 1 blue (pressed), 2 green, 3 red. The same colour is not written twice.
void showColor(int color) {
  if (color == ledColor) return;
  ledColor = color;
  if (color == 1) setColor(0, 0, 32);     // Blue
  else if (color == 2) setColor(0, 64, 0); // Green
  else if (color == 3) setColor(64, 0, 0); // Red
  else setColor(0, 0, 0);
}

void setup() {
  Serial.begin(115200);
  pinMode(PIN_BUTTON, INPUT_PULLUP);      // HIGH while not pressed
  showColor(0);                           // Start with the LED off
  Serial.println("Knock the code with the button");
}

void loop() {
  unsigned long now = millis();

  // While the result shows, the button is ignored; after that it is ready for a new code.
  if (result != 0) {
    if (now - resultStartMs >= RESULT_MS) {
      result = 0;
    } else if (result == 1) {
      showColor(2);                       // Right: steady green
    } else {
      showColor((now - resultStartMs) % 200 < 100 ? 3 : 0);   // Wrong: fast red
    }
    return;
  }

  // ============ BUTTON ============
  int reading = digitalRead(PIN_BUTTON);
  if (reading != lastReading) {           // Reading changed
    lastChangeMs = now;
    lastReading = reading;
  }
  if (now - lastChangeMs >= DEBOUNCE_MS && reading != buttonState) {
    buttonState = reading;
    if (buttonState == LOW) {             // Pressed
      pressStartMs = now;
    } else if (knockCount < MAX_KNOCKS) { // Released: short or long?
      bool isLong = now - pressStartMs >= LONG_MS;
      entered[knockCount] = isLong ? 'L' : 'S';
      knockCount++;
      lastReleaseMs = now;
      if (isLong) Serial.println("Long");
      else Serial.println("Short");
    }
  }
  showColor(buttonState == LOW ? 1 : 0);  // Blue while pressed

  // ============ CHECK ============
  if (knockCount > 0 && buttonState == HIGH && now - lastReleaseMs >= END_MS) {
    entered[knockCount] = '\0';           // End the text
    if (strcmp(entered, SECRET_CODE) == 0) {
      result = 1;
      Serial.println("Right code!");
    } else {
      result = 2;
      Serial.println("Wrong code");
    }
    resultStartMs = now;
    knockCount = 0;
  }
}
