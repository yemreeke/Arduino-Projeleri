// ─────────────────────────────────────────
//   BlueGrays · bluegrays.com
//   Morse Code Lamp with the Deneyap Kart: Turn a Word from the Serial Monitor into LED Flashes
// ─────────────────────────────────────────
// Type a word in the Serial Monitor (115200) and the LED on the board
// blinks it in Morse code: a dot is 0.2 seconds, a dash 0.6 seconds.
// Letters (A-Z) and digits (0-9) are sent, accented letters become the
// nearest Latin letter. No extra parts are needed.
//
// Pins:
//   D9 (RGBLED) -> Onboard RGB LED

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
const unsigned long UNIT_MS = 200;        // Length of one dot (ms)
const int LINE_SIZE = 32;                 // Longest word (characters)

// Morse code of the letters A to Z and the digits 0 to 9.
const char *LETTER_CODES[26] = {
  ".-", "-...", "-.-.", "-..", ".", "..-.", "--.", "....", "..", ".---", "-.-", ".-..", "--",
  "-.", "---", ".--.", "--.-", ".-.", "...", "-", "..-", "...-", ".--", "-..-", "-.--", "--.."
};
const char *DIGIT_CODES[10] = {
  "-----", ".----", "..---", "...--", "....-", ".....", "-....", "--...", "---..", "----."
};

char line[LINE_SIZE];                      // Incoming line
int lineLength = 0;                       // Characters in the line

// Two-byte UTF-8 letters and their ASCII stand-ins: the Turkish letters (dotless i, s, g, u, o, c
// with their capitals), the Azerbaijani schwa and common accented Latin letters. That way a word
// typed with or without these letters becomes the same word.
struct Letter {
  uint8_t first;
  uint8_t second;
  char ascii;
};
const Letter LETTERS[] = {
  {0xC4, 0xB1, 'i'}, {0xC4, 0xB0, 'i'}, {0xC5, 0x9F, 's'}, {0xC5, 0x9E, 's'},
  {0xC4, 0x9F, 'g'}, {0xC4, 0x9E, 'g'}, {0xC3, 0xBC, 'u'}, {0xC3, 0x9C, 'u'},
  {0xC3, 0xB6, 'o'}, {0xC3, 0x96, 'o'}, {0xC3, 0xA7, 'c'}, {0xC3, 0x87, 'c'},
  {0xC9, 0x99, 'e'}, {0xC6, 0x8F, 'e'}, {0xC3, 0xA9, 'e'}, {0xC3, 0xA8, 'e'},
  {0xC3, 0xAA, 'e'}, {0xC3, 0xA1, 'a'}, {0xC3, 0xA0, 'a'}, {0xC3, 0xA2, 'a'},
  {0xC3, 0xA4, 'a'}, {0xC3, 0xAD, 'i'}, {0xC3, 0xB3, 'o'}, {0xC3, 0xBA, 'u'},
  {0xC3, 0xB1, 'n'}, {0xC8, 0x99, 's'}, {0xC8, 0x9B, 't'}, {0xC4, 0x83, 'a'}
};
const int LETTER_COUNT = sizeof(LETTERS) / sizeof(LETTERS[0]);

// Simplifies the text in place: capitals become lowercase, the letters above become ASCII and
// spaces at both ends are dropped. Non-Latin scripts (like Japanese or Russian) stay as they are.
void normalizeText(char *text) {
  int out = 0;
  for (int i = 0; text[i] != 0; i++) {
    uint8_t c = text[i];
    if (c == ' ' && out == 0) {
      continue;                           // Leading space
    }
    if (c >= 'A' && c <= 'Z') {
      text[out++] = c + ('a' - 'A');
      continue;
    }
    bool folded = false;
    for (int k = 0; k < LETTER_COUNT && text[i + 1] != 0; k++) {
      if (LETTERS[k].first == c && LETTERS[k].second == (uint8_t)text[i + 1]) {
        text[out++] = LETTERS[k].ascii;
        i++;                              // Skip the second byte
        folded = true;
        break;
      }
    }
    if (!folded) {
      text[out++] = c;
    }
  }
  while (out > 0 && text[out - 1] == ' ') {
    out--;                                // Trailing space
  }
  text[out] = 0;
}

// Collects the characters coming from the Serial port up to the end of the line; returns true when
// a line is complete.
bool readLine() {
  while (Serial.available() > 0) {
    char c = Serial.read();
    if (c == '\n' || c == '\r') {
      if (lineLength > 0) {
        line[lineLength] = 0;
        lineLength = 0;
        return true;
      }
    } else if (lineLength < LINE_SIZE - 1) {
      line[lineLength++] = c;
    }
  }
  return false;
}

// Returns the Morse code of a character, or NULL if it has none.
const char *codeFor(char c) {
  if (c >= 'a' && c <= 'z') {
    return LETTER_CODES[c - 'a'];
  }
  if (c >= '0' && c <= '9') {
    return DIGIT_CODES[c - '0'];
  }
  return NULL;
}

// Lights the LED for units dot lengths, then keeps it off for one dot length (gap between signals).
void signal(unsigned long units) {
  digitalWrite(PIN_LED, LED_ON);
  delay(units * UNIT_MS);
  digitalWrite(PIN_LED, LED_OFF);
  delay(UNIT_MS);
}

// Sends the text in Morse code. The gap is 3 dot lengths between letters and 7 between words.
void sendMorse(char *text) {
  Serial.print("Morse: ");
  for (int i = 0; text[i] != 0; i++) {
    if (text[i] == ' ') {
      Serial.print("  ");
      delay(4 * UNIT_MS);                 // 3 + 4 = 7 dots
      continue;
    }
    const char *code = codeFor(text[i]);
    if (code == NULL) {
      continue;                           // A character without a code is skipped
    }
    Serial.print(code);
    Serial.print(" ");
    for (int k = 0; code[k] != 0; k++) {
      signal(code[k] == '.' ? 1 : 3);     // Dot 1, dash 3
    }
    delay(2 * UNIT_MS);                   // 1 + 2 = 3 dots
  }
  Serial.println();
  Serial.println("Done");
}

void setup() {
  Serial.begin(115200);
  pinMode(PIN_LED, OUTPUT);
  digitalWrite(PIN_LED, LED_OFF);         // Start with the LED off
  Serial.println("Type a word");
}

void loop() {
  if (readLine()) {
    normalizeText(line);
    sendMorse(line);
  }
}
