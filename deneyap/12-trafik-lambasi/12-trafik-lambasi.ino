// ─────────────────────────────────────────
//   BlueGrays · bluegrays.com
//   Deneyap Kart ile Tek LED'le Trafik Lambası: Yaya Butonu ve Durum Makinesi
// ─────────────────────────────────────────
// Kartın üzerindeki tek RGB LED trafik lambası gibi yeşil, sarı ve kırmızı
// yanar. Karttaki butona basmak yaya isteğidir: yeşil kısa kesilir,
// kırmızı daha uzun yanar ve yayalar geçer. Ek parça gerekmez. Seri Port
// Ekranı'nda (115200) her renk ve yaya isteği yazar.
//
// Pinler:
//   D15 (GPKEY) -> Kart üstü buton, basınca LOW
//   D9 (RGBLED) -> Kart üstü RGB LED

const uint8_t PIN_BUTTON = GPKEY;

// ============ AYARLAR ============
const unsigned long DEBOUNCE_MS = 50;     // Sıçrama bekleme süresi (ms)
const unsigned long GREEN_MS = 6000;      // Yeşil süresi (ms)
const unsigned long MIN_GREEN_MS = 2000;  // İstek olunca en kısa yeşil (ms)
const unsigned long YELLOW_MS = 2000;     // Sarı süresi (ms)
const unsigned long RED_MS = 5000;        // Kırmızı süresi (ms)
const unsigned long WALK_MS = 8000;       // Yaya geçerken kırmızı (ms)

// Lambanın üç durumu.
enum LightState { LIGHT_GREEN, LIGHT_YELLOW, LIGHT_RED };

LightState light = LIGHT_GREEN;
unsigned long stateStartMs = 0;           // Durumun başladığı an
unsigned long redMs = RED_MS;             // Bu kırmızının süresi
bool walkRequest = false;                 // Yaya isteği bekliyor mu
int lastReading = HIGH;                   // Son ham okuma
int buttonState = HIGH;                   // Sıçraması ayıklanmış durum
unsigned long lastChangeMs = 0;           // Ham okumanın son değiştiği an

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

// Butona basıldığı anı bir kez döndürür. Okuma DEBOUNCE_MS boyunca değişmeden kalırsa gerçek bir
// değişimdir; yalnız HIGH'tan LOW'a geçiş basış sayılır.
bool buttonPressed() {
  int reading = digitalRead(PIN_BUTTON);
  if (reading != lastReading) {           // Okuma değişti, süreyi yeniden başlat
    lastChangeMs = millis();
    lastReading = reading;
  }
  if (millis() - lastChangeMs >= DEBOUNCE_MS && reading != buttonState) {
    buttonState = reading;
    return buttonState == LOW;
  }
  return false;
}

// Yeni duruma geçer, rengini yakar ve adını Seri Port'a yazar.
void setLight(LightState next) {
  light = next;
  stateStartMs = millis();
  if (light == LIGHT_GREEN) {
    setColor(0, 64, 0);
    Serial.println("Yeşil");
  } else if (light == LIGHT_YELLOW) {
    setColor(64, 40, 0);
    Serial.println("Sarı");
  } else {
    setColor(64, 0, 0);
    Serial.println("Kırmızı");
  }
}

void setup() {
  Serial.begin(115200);
  pinMode(PIN_BUTTON, INPUT_PULLUP);      // Basılı değilken HIGH
  setLight(LIGHT_GREEN);
}

void loop() {
  if (buttonPressed() && !walkRequest) {
    walkRequest = true;
    Serial.println("Yaya isteği alındı");
  }

  unsigned long elapsed = millis() - stateStartMs;
  if (light == LIGHT_GREEN) {
    // İstek varsa yeşil en az MIN_GREEN_MS yanar, sonra sarıya geçer.
    if (elapsed >= GREEN_MS || (walkRequest && elapsed >= MIN_GREEN_MS)) {
      setLight(LIGHT_YELLOW);
    }
  } else if (light == LIGHT_YELLOW) {
    if (elapsed >= YELLOW_MS) {
      redMs = walkRequest ? WALK_MS : RED_MS;
      setLight(LIGHT_RED);
      if (walkRequest) {
        Serial.println("Yayalar geçebilir");
        walkRequest = false;
      }
    }
  } else if (elapsed >= redMs) {
    setLight(LIGHT_GREEN);
  }
}
