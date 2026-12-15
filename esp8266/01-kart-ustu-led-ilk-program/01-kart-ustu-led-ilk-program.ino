// ─────────────────────────────────────────
//   BlueGrays · bluegrays.com
//   ESP8266 Kart Üstü LED ile İlk Program: NodeMCU'da Yavaş Yanıp Sönme ve Kalp Atışı
// ─────────────────────────────────────────
// NodeMCU'nun üzerindeki mavi LED önce üç kez yavaşça yanıp söner, sonra
// dört kez kalp atışı gibi çift vuruş yapar ve baştan başlar. Ek parça
// gerekmez, yalnız USB kablosu yeter. Seri Port Ekranı'nda (115200) hangi
// bölümün çalıştığı yazar.
//
// Pinler:
//   D4 (GPIO2) -> Kart üstü mavi LED

// Kart üstü LED ters çalışır: pine LOW yazınca yanar, HIGH yazınca söner. Karıştırmamak için LED_ON
// ve LED_OFF adlarını kullanıyoruz.
const uint8_t PIN_LED = LED_BUILTIN;      // GPIO2, kartta D4 yazar
const uint8_t LED_ON = LOW;
const uint8_t LED_OFF = HIGH;

// ============ AYARLAR ============
const int SLOW_BLINKS = 3;                // Yavaş yanıp sönme sayısı
const unsigned long SLOW_MS = 500;        // Yanık ve sönük süresi (ms)
const int HEARTBEATS = 4;                 // Kalp atışı sayısı
const unsigned long BEAT_MS = 100;        // Bir vuruşun süresi (ms)
const unsigned long BEAT_GAP_MS = 150;    // İki vuruş arası (ms)
const unsigned long BEAT_REST_MS = 650;   // Atış arası dinlenme (ms)

// LED'i onMs kadar yakar, sonra offMs kadar söndürür.
void flash(unsigned long onMs, unsigned long offMs) {
  digitalWrite(PIN_LED, LED_ON);
  delay(onMs);
  digitalWrite(PIN_LED, LED_OFF);
  delay(offMs);
}

void setup() {
  Serial.begin(115200);
  pinMode(PIN_LED, OUTPUT);
  digitalWrite(PIN_LED, LED_OFF);         // LED sönük başlasın
  Serial.println();
  Serial.println("ESP8266 hazir");
}

void loop() {
  Serial.println("Yavas yanip sonme");
  for (int i = 0; i < SLOW_BLINKS; i++) {
    flash(SLOW_MS, SLOW_MS);
  }

  // Kalp atışı: iki kısa vuruş, sonra uzun bir dinlenme.
  Serial.println("Kalp atisi");
  for (int i = 0; i < HEARTBEATS; i++) {
    flash(BEAT_MS, BEAT_GAP_MS);
    flash(BEAT_MS, BEAT_REST_MS);
  }
}
