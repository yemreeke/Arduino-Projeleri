// ─────────────────────────────────────────
//   BlueGrays · bluegrays.com
//   ESP32 MQ-2 Gaz/Duman Dedektörü Alarmı
// ─────────────────────────────────────────
// MQ-2 modülünün dijital eşik çıkışı (DO) okunur. Gaz ya da duman eşiği
// aşılınca uyarı LED'i yanar ve pasif buzzer 800/1200 Hz arasında 0.2
// sn'de bir geçen siren çalar. Eşik modül üzerindeki trimpot ile ayarlanır
// (Arduino Core 3.0+).
//
// Pinler:
//   GPIO 4  -> MQ-2 DO (dijital eşik çıkışı)
//   GPIO 18 -> Buzzer + bacağı
//   GPIO 5  -> Kırmızı LED (220 ohm dirençle)
//   MQ-2 VCC -> 5V (VIN), GND -> GND

// Pin tanımları
const int MQ2_DO_PIN  = 4;    // MQ-2 D0 (dijital eşik çıkışı)
const int BUZZER_PIN  = 18;   // Pasif buzzer
const int LED_PIN     = 5;    // Uyarı LED + 220R

// Isınma süresi (ms): MQ-2'nin ısıtıcısı dakikalarca ısınır. Wokwi'de 2000 yeterli.
const unsigned long WARMUP_MS = 60000;
bool warmedUp = false;        // Isınma bitti mi

void setup() {
  pinMode(MQ2_DO_PIN, INPUT);
  pinMode(BUZZER_PIN, OUTPUT);
  pinMode(LED_PIN, OUTPUT);
  digitalWrite(BUZZER_PIN, LOW);
  digitalWrite(LED_PIN, LOW);
}

void loop() {
  // Isınma: DO okuması yok sayılır, LED bloklamadan yavaşça yanıp söner
  if (!warmedUp) {
    if (millis() < WARMUP_MS) {
      digitalWrite(LED_PIN, (millis() / 500) % 2);   // 0.5 sn yanık, 0.5 sn sönük
      return;
    }
    warmedUp = true;
  }

  // MQ-2 D0 normalde HIGH, eşik aşılınca LOW
  int gasState = digitalRead(MQ2_DO_PIN);

  if (gasState == LOW) {
    // Alarm: LED yanar, buzzer iki tonlu siren çalar
    digitalWrite(LED_PIN, HIGH);
    tone(BUZZER_PIN, 800);    // Kalın ses
    delay(200);
    tone(BUZZER_PIN, 1200);   // Yüksek ton
    delay(200);
  } else {
    // Bekleme: LED ve buzzer kapalı
    digitalWrite(LED_PIN, LOW);
    noTone(BUZZER_PIN);
    delay(50);
  }
}
