// ─────────────────────────────────────────
//   BlueGrays · bluegrays.com
//   Deneyap Kart ile Mors Feneri: Seri Port'a Yazdığın Kelimeyi LED ile Mors Koduna Çevir
// ─────────────────────────────────────────
// Seri Port Ekranı'na (115200) bir kelime yaz, kartın üzerindeki LED onu
// Mors koduyla yanıp söndürür: nokta 0.2 saniye, çizgi 0.6 saniye. Harfler
// (A-Z) ve rakamlar (0-9) gönderilir, Türkçe harfler (ş, ğ, ü, ö, ç, ı) en
// yakın Latin harfe çevrilir. Ek parça gerekmez.
//
// Pinler:
//   D9 (RGBLED) -> Kart üstü RGB LED

const uint8_t PIN_LED = LED_BUILTIN;

// İlk Deneyap Kart'ta RGB LED ortak anotludur, LOW ile yanar; diğer kartlarda HIGH ile yanar.
#ifdef ARDUINO_DYDK
const uint8_t LED_ON = LOW;
const uint8_t LED_OFF = HIGH;
#else
const uint8_t LED_ON = HIGH;
const uint8_t LED_OFF = LOW;
#endif

// ============ AYARLAR ============
const unsigned long UNIT_MS = 200;        // Bir noktanın süresi (ms)
const int LINE_SIZE = 32;                 // En uzun kelime (harf)

// A'dan Z'ye harflerin ve 0'dan 9'a rakamların Mors kodu.
const char *LETTER_CODES[26] = {
  ".-", "-...", "-.-.", "-..", ".", "..-.", "--.", "....", "..", ".---", "-.-", ".-..", "--",
  "-.", "---", ".--.", "--.-", ".-.", "...", "-", "..-", "...-", ".--", "-..-", "-.--", "--.."
};
const char *DIGIT_CODES[10] = {
  "-----", ".----", "..---", "...--", "....-", ".....", "-....", "--...", "---..", "----."
};

char line[LINE_SIZE];                      // Gelen satır
int lineLength = 0;                       // Satırdaki harf sayısı

// İki baytlık UTF-8 harfler ve ASCII karşılıkları: Türkçe harfler (noktasız ı, ş, ğ, ü, ö, ç ve
// büyükleri), Azerbaycanca ə ve sık kullanılan aksanlı Latin harfler. Böylece bu harflerle ya da
// bunlarsız yazılan kelime aynı olur.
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

// Yazıyı yerinde sadeleştirir: büyük harf küçüğe iner, yukarıdaki harfler ASCII'ye iner, baştaki ve
// sondaki boşluklar atılır. Latin olmayan yazılar (Japonca, Rusça gibi) olduğu gibi kalır.
void normalizeText(char *text) {
  int out = 0;
  for (int i = 0; text[i] != 0; i++) {
    uint8_t c = text[i];
    if (c == ' ' && out == 0) {
      continue;                           // Baştaki boşluk
    }
    if (c >= 'A' && c <= 'Z') {
      text[out++] = c + ('a' - 'A');
      continue;
    }
    bool folded = false;
    for (int k = 0; k < LETTER_COUNT && text[i + 1] != 0; k++) {
      if (LETTERS[k].first == c && LETTERS[k].second == (uint8_t)text[i + 1]) {
        text[out++] = LETTERS[k].ascii;
        i++;                              // İkinci baytı atla
        folded = true;
        break;
      }
    }
    if (!folded) {
      text[out++] = c;
    }
  }
  while (out > 0 && text[out - 1] == ' ') {
    out--;                                // Sondaki boşluk
  }
  text[out] = 0;
}

// Seri Port'tan gelen harfleri satır sonuna kadar biriktirir; satır bitince true döndürür.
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

// Bir harfin Mors kodunu döndürür; kodu yoksa NULL.
const char *codeFor(char c) {
  if (c >= 'a' && c <= 'z') {
    return LETTER_CODES[c - 'a'];
  }
  if (c >= '0' && c <= '9') {
    return DIGIT_CODES[c - '0'];
  }
  return NULL;
}

// LED'i units nokta boyu yakar, sonra bir nokta boyu söndürür (işaretler arası boşluk).
void signal(unsigned long units) {
  digitalWrite(PIN_LED, LED_ON);
  delay(units * UNIT_MS);
  digitalWrite(PIN_LED, LED_OFF);
  delay(UNIT_MS);
}

// Kelimeyi Mors koduyla gönderir. Harf arası 3, kelime arası 7 nokta boyu karanlıktır.
void sendMorse(char *text) {
  Serial.print("Mors: ");
  for (int i = 0; text[i] != 0; i++) {
    if (text[i] == ' ') {
      Serial.print("  ");
      delay(4 * UNIT_MS);                 // 3 + 4 = 7 nokta
      continue;
    }
    const char *code = codeFor(text[i]);
    if (code == NULL) {
      continue;                           // Kodu olmayan harf atlanır
    }
    Serial.print(code);
    Serial.print(" ");
    for (int k = 0; code[k] != 0; k++) {
      signal(code[k] == '.' ? 1 : 3);     // Nokta 1, çizgi 3
    }
    delay(2 * UNIT_MS);                   // 1 + 2 = 3 nokta
  }
  Serial.println();
  Serial.println("Bitti");
}

void setup() {
  Serial.begin(115200);
  pinMode(PIN_LED, OUTPUT);
  digitalWrite(PIN_LED, LED_OFF);         // LED sönük başlasın
  Serial.println("Bir kelime yaz");
}

void loop() {
  if (readLine()) {
    normalizeText(line);
    sendMorse(line);
  }
}
