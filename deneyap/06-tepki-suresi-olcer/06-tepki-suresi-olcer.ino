// ─────────────────────────────────────────
//   BlueGrays · bluegrays.com
//   Deneyap Kart ile Tepki Süresi Ölçer: Kart Üstü Buton ve RGB LED ile Refleks Oyunu
// ─────────────────────────────────────────
// LED kırmızı yanar ve 2 ile 5 saniye arasında rastgele bir anda yeşile
// döner. Yeşili görünce karttaki butona hemen bas: tepki süren milisaniye
// olarak Seri Port Ekranı'na (115200) yazar, en iyi süren de saklanır.
// Erken basarsan tur sayılmaz. Ek parça gerekmez.
//
// Pinler:
//   D15 (GPKEY) -> Kart üstü buton, basınca LOW
//   D9 (RGBLED) -> Kart üstü RGB LED

const uint8_t PIN_BUTTON = GPKEY;

// ============ AYARLAR ============
const unsigned long MIN_WAIT_MS = 2000;   // En kısa bekleme (ms)
const unsigned long MAX_WAIT_MS = 5000;   // En uzun bekleme (ms)
const unsigned long TIMEOUT_MS = 3000;    // Yeşilde en uzun bekleme (ms)
const unsigned long RESULT_MS = 2000;     // Sonucun ekranda kalma süresi (ms)
const unsigned long DEBOUNCE_MS = 50;     // İki kenar arası en az süre (ms)

// Oyunun üç durumu: kırmızıda bekleme, yeşilde basış bekleme, sonuç.
enum GameState { STATE_WAIT, STATE_GO, STATE_RESULT };

GameState state = STATE_WAIT;
unsigned long stateStartMs = 0;           // Durumun başladığı an
unsigned long waitMs = 0;                 // Bu turun rastgele beklemesi
unsigned long bestMs = 0;                 // En iyi süre, 0 = henüz yok
int lastReading = HIGH;                   // Son kabul edilen okuma
unsigned long lastEdgeMs = 0;             // Son kenarın anı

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

// Butona basıldığı anı yakalar (HIGH'tan LOW'a). Bir kenardan sonra DEBOUNCE_MS boyunca yeni kenar
// kabul edilmez; böylece sıçrama ikinci bir basış sayılmaz ama ilk basış hiç gecikmez.
bool buttonPressed() {
  int reading = digitalRead(PIN_BUTTON);
  if (reading == lastReading || millis() - lastEdgeMs < DEBOUNCE_MS) {
    return false;
  }
  lastReading = reading;
  lastEdgeMs = millis();
  return reading == LOW;
}

// Yeni tur: LED kırmızı yanar, bekleme süresi rastgele seçilir.
void startRound() {
  state = STATE_WAIT;
  stateStartMs = millis();
  waitMs = random(MIN_WAIT_MS, MAX_WAIT_MS + 1);
  setColor(64, 0, 0);
  Serial.println("Hazır ol");
}

// Sonuç rengini yakar ve RESULT_MS boyunca sonuç durumunda kalır.
void showResult(uint8_t red, uint8_t green, uint8_t blue) {
  setColor(red, green, blue);
  state = STATE_RESULT;
  stateStartMs = millis();
}

void setup() {
  Serial.begin(115200);
  pinMode(PIN_BUTTON, INPUT_PULLUP);      // Basılı değilken HIGH
  startRound();
}

void loop() {
  bool pressed = buttonPressed();
  unsigned long elapsed = millis() - stateStartMs;

  if (state == STATE_WAIT) {
    if (pressed) {                        // Yeşilden önce basıldı
      Serial.println("Erken bastın");
      showResult(64, 32, 0);              // Turuncu
    } else if (elapsed >= waitMs) {
      state = STATE_GO;
      stateStartMs = millis();
      setColor(0, 64, 0);                 // Yeşil: şimdi bas
    }
  } else if (state == STATE_GO) {
    if (pressed) {
      unsigned long reactionMs = elapsed;
      Serial.print("Tepki süresi: ");
      Serial.print(reactionMs);
      Serial.println(" ms");
      if (bestMs == 0 || reactionMs < bestMs) {
        bestMs = reactionMs;
      }
      Serial.print("En iyi: ");
      Serial.print(bestMs);
      Serial.println(" ms");
      showResult(0, 0, 64);               // Mavi
    } else if (elapsed >= TIMEOUT_MS) {
      Serial.println("Süre doldu");
      showResult(0, 0, 0);
    }
  } else if (elapsed >= RESULT_MS) {      // Sonuç gösterildi, yeni tur
    startRound();
  }
}
