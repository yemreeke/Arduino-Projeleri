// ─────────────────────────────────────────
//   BlueGrays · bluegrays.com
//   Deneyap Kart ile Renk Komutu: Seri Port'a Renk Adını Yaz, RGB LED O Renge Dönsün
// ─────────────────────────────────────────
// Seri Port Ekranı'na (115200) bir renk adı yaz, kartın üzerindeki RGB LED
// o renge döner: kırmızı, yeşil, mavi, sarı, camgöbeği, mor, beyaz ya da
// kapat. Büyük harf ve Türkçe harfler sorun değil (KIRMIZI, kirmizi,
// kırmızı aynı). İngilizce adlar (red, green ...) her zaman çalışır. Ek
// parça gerekmez.
//
// Pinler:
//   D9 (RGBLED) -> Kart üstü RGB LED

// ============ AYARLAR ============
const int LINE_SIZE = 32;                 // En uzun komut (harf)
const int COLOR_COUNT = 8;                // Renk sayısı

// Komut kelimeleri, küçük harf ve ASCII (normalizeText'ten geçmiş biçimde yazılır).
const char *COLOR_WORDS[COLOR_COUNT] = {
  "kirmizi", "yesil", "mavi", "sari",
  "camgobegi", "mor", "beyaz", "kapat"
};
// İngilizce adlar her dilde de çalışır.
const char *ENGLISH_WORDS[COLOR_COUNT] = {
  "red", "green", "blue", "yellow", "cyan", "magenta", "white", "off"
};
// Her rengin kırmızı, yeşil ve mavi değeri (en fazla 64).
const uint8_t COLOR_VALUES[COLOR_COUNT][3] = {
  {64, 0, 0}, {0, 64, 0}, {0, 0, 64}, {64, 40, 0},
  {0, 64, 64}, {64, 0, 64}, {64, 64, 64}, {0, 0, 0}
};

char line[LINE_SIZE];                      // Gelen satır
int lineLength = 0;                       // Satırdaki harf sayısı

// Rengi kartın LED'ine yazar. Adreslenebilir LED'li kartlarda (1A v2 gibi) rgbLedWrite, üç bacaklı
// RGB LED'li kartlarda (Deneyap Kart, Mini) her bacağa ayrı analogWrite kullanılır. İlk Deneyap
// Kart'ta LED ortak anotludur, LOW ile yanar: değerler 255'ten çıkarılarak ters çevrilir.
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

// Satırı renk kelimeleriyle karşılaştırır; bulursa rengi yakar, bulamazsa uyarır.
void handleCommand(char *text) {
  normalizeText(text);
  if (text[0] == 0) {
    return;
  }
  for (int i = 0; i < COLOR_COUNT; i++) {
    if (strcmp(text, COLOR_WORDS[i]) == 0 || strcmp(text, ENGLISH_WORDS[i]) == 0) {
      setColor(COLOR_VALUES[i][0], COLOR_VALUES[i][1], COLOR_VALUES[i][2]);
      Serial.print("Renk: ");
      Serial.println(COLOR_WORDS[i]);
      return;
    }
  }
  Serial.print("Bilinmeyen renk: ");
  Serial.println(text);
}

void setup() {
  Serial.begin(115200);
  setColor(0, 0, 0);                      // LED sönük başlasın
  Serial.println("Bir renk yaz");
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
