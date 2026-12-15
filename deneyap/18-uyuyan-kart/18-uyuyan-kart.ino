// ─────────────────────────────────────────
//   BlueGrays · bluegrays.com
//   Deneyap Kart ile Uyuyan Kart: Derin Uyku, Butonla Uyanma ve RTC Belleği
// ─────────────────────────────────────────
// Kart uyanıp kaç kez uyandığını LED ile gösterir, sonra derin uykuya
// geçer ve neredeyse hiç enerji harcamaz. Butona basınca uyanır. Uyanma
// sayısı uyku boyunca silinmeyen RTC belleğinde tutulur. LED onları uzun,
// birleri kısa yanışlarla gösterir. Kart G'de buton derin uykudan
// uyandıramadığı için hafif uyku kullanılır. Seri Port Ekranı'nda (115200)
// uyanma sebebi yazar.
//
// Pinler:
//   D15 (GPKEY) -> Kart üstü buton, uyandırır
//   D9 (RGBLED) -> Kart üstü RGB LED

const uint8_t PIN_BUTTON = GPKEY;
const uint8_t PIN_LED = LED_BUILTIN;
// Deneyap Kart'ta LED LOW ile yanar (ortak anot)
#ifdef ARDUINO_DYDK
const uint8_t LED_ON = LOW;
const uint8_t LED_OFF = HIGH;
#else
const uint8_t LED_ON = HIGH;
const uint8_t LED_OFF = LOW;
#endif

// ============ AYARLAR ============
const unsigned long LONG_BLINK_MS = 700;  // Onlar için yanış (ms)
const unsigned long SHORT_BLINK_MS = 200; // Birler için yanış (ms)
const unsigned long GAP_MS = 300;         // İki yanış arası (ms)

// RTC_DATA_ATTR değişkeni RTC belleğinde tutar: derin uykuda silinmez, yalnız güç kesilince ya da
// RES'e basınca sıfırlanır.
RTC_DATA_ATTR int wakeCount = 0;

// LED'i bir kez yak ve söndür
void blink(unsigned long onMs) {
  digitalWrite(PIN_LED, LED_ON);
  delay(onMs);
  digitalWrite(PIN_LED, LED_OFF);
  delay(GAP_MS);
}

// Uyanma sebebine bakar, sayıyı artırır, Seri Port'a yazar ve LED ile gösterir.
void handleWake() {
  esp_sleep_wakeup_cause_t cause = esp_sleep_get_wakeup_cause();
  if (cause == ESP_SLEEP_WAKEUP_UNDEFINED) {
    Serial.println("Kart açıldı");
  } else {
    wakeCount++;
    Serial.print("Butonla uyandım, sayı: ");
    Serial.println(wakeCount);
  }
  for (int i = 0; i < wakeCount / 10; i++) blink(LONG_BLINK_MS);   // Onlar
  for (int i = 0; i < wakeCount % 10; i++) blink(SHORT_BLINK_MS);  // Birler
}

// Buton bırakılınca uykuya geçer. Basılı tutarken uyursa hemen yeniden uyanırdı.
void goToSleep() {
  while (digitalRead(PIN_BUTTON) == LOW) {
    delay(10);
  }
  Serial.println("Uyuyorum, uyandırmak için butona bas");
  Serial.flush();
  digitalWrite(PIN_LED, LED_OFF);
#if SOC_PM_SUPPORT_EXT0_WAKEUP
  // Derin uyku: GPKEY LOW olunca uyan. Uyanınca kart baştan başlar, kod setup'tan çalışır.
  esp_sleep_enable_ext0_wakeup((gpio_num_t)PIN_BUTTON, 0);
  esp_deep_sleep_start();
#else
  // Kart G (ESP32-C3) derin uykudan yalnız GPIO0-5 ile uyanır, butonu ise GPIO9'da. Bu yüzden hafif
  // uyku kullanılır: kod uyandığında kaldığı yerden devam eder.
  gpio_wakeup_enable((gpio_num_t)PIN_BUTTON, GPIO_INTR_LOW_LEVEL);
  esp_sleep_enable_gpio_wakeup();
  esp_light_sleep_start();
#endif
}

void setup() {
  Serial.begin(115200);
  pinMode(PIN_BUTTON, INPUT_PULLUP);      // Basılı değilken HIGH
  pinMode(PIN_LED, OUTPUT);
  digitalWrite(PIN_LED, LED_OFF);         // LED sönük başlasın
  delay(1000);                            // Seri Port'un bağlanmasını bekle
  handleWake();
}

void loop() {
  goToSleep();
  handleWake();                           // Yalnız hafif uykudan sonra
}
