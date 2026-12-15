// ─────────────────────────────────────────
//   BlueGrays · bluegrays.com
//   Colour Command with the Deneyap Kart: Type a Colour in the Serial Monitor and the RGB LED Turns That Colour
// ─────────────────────────────────────────
// Type a colour name in the Serial Monitor (115200) and the RGB LED on the
// board turns that colour: red, green, blue, yellow, cyan, magenta, white
// or off. Capitals and accented letters do not matter. The English names
// always work too. No extra parts are needed.
//
// Pins:
//   D9 (RGBLED) -> Onboard RGB LED

// ============ SETTINGS ============
const int LINE_SIZE = 32;                 // Longest command (characters)
const int COLOR_COUNT = 8;                // Number of colours

// The command words, lowercase and ASCII (written the way normalizeText leaves them).
const char *COLOR_WORDS[COLOR_COUNT] = {
  "red", "green", "blue", "yellow",
  "cyan", "magenta", "white", "off"
};
// The English names work in every language too.
const char *ENGLISH_WORDS[COLOR_COUNT] = {
  "red", "green", "blue", "yellow", "cyan", "magenta", "white", "off"
};
// The red, green and blue value of each colour (at most 64).
const uint8_t COLOR_VALUES[COLOR_COUNT][3] = {
  {64, 0, 0}, {0, 64, 0}, {0, 0, 64}, {64, 40, 0},
  {0, 64, 64}, {64, 0, 64}, {64, 64, 64}, {0, 0, 0}
};

char line[LINE_SIZE];                      // Incoming line
int lineLength = 0;                       // Characters in the line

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

// Compares the line with the colour words; lights the colour if found, warns otherwise.
void handleCommand(char *text) {
  normalizeText(text);
  if (text[0] == 0) {
    return;
  }
  for (int i = 0; i < COLOR_COUNT; i++) {
    if (strcmp(text, COLOR_WORDS[i]) == 0 || strcmp(text, ENGLISH_WORDS[i]) == 0) {
      setColor(COLOR_VALUES[i][0], COLOR_VALUES[i][1], COLOR_VALUES[i][2]);
      Serial.print("Colour: ");
      Serial.println(COLOR_WORDS[i]);
      return;
    }
  }
  Serial.print("Unknown colour: ");
  Serial.println(text);
}

void setup() {
  Serial.begin(115200);
  setColor(0, 0, 0);                      // Start with the LED off
  Serial.println("Type a colour");
  for (int i = 0; i < COLOR_COUNT; i++) {
    Serial.print(COLOR_WORDS[i]);
    Serial.print(i < COLOR_COUNT - 1 ? ", " : "\n");
  }
}

void loop() {
  if (readLine()) {
    handleCommand(line);
  }
}
