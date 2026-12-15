// ─────────────────────────────────────────
//   BlueGrays · bluegrays.com
//   mBot Zamanlayıcı: 10 Saniyede Bir Çeyrek Dönüş
// ─────────────────────────────────────────
// Butona basınca zamanlayıcı başlar ve mBot her on saniyede bir sağa
// çeyrek tur döner; arada hareketsiz bekler. Ek parça gerekmez.
//
// Pinler:
//   M1 (D6, D7) -> Sol motor
//   M2 (D5, D4) -> Sağ motor
//   A7 -> Kart üstü buton

#include <MeMCore.h>

const uint8_t PIN_BUTTON = A7;            // Kart üstü buton

// ============ AYARLAR ============
const unsigned long INTERVAL_MS = 10000;  // İki dönüş arası süre (ms)
const int TURN_SPEED = 100;               // Dönüş hızı, 0-255
const unsigned long TURN_MS = 455;        // Çeyrek dönüş süresi (ms)
const int PRESS_LIMIT = 100;              // Bu değerin altı basılı demek
const unsigned long POLL_MS = 20;         // Butona bakma aralığı (ms)

MeDCMotor motorLeft(M1);                  // Sol motor
MeDCMotor motorRight(M2);                 // Sağ motor
bool running = false;                     // Zamanlayıcı başladı mı
unsigned long lastTurn = 0;               // Son dönüşün başladığı an (ms)

// Butona basılıysa true döner. Buton A7'yi GND'ye çeker, bu yüzden basılıyken okunan değer
// küçüktür.
bool isPressed() {
  return analogRead(PIN_BUTTON) < PRESS_LIMIT;
}

// Robotu olduğu yerde sağa çevirir: sol teker ileri, sağ teker geri döner.
void turnRight(int speed) {
  motorLeft.run(-speed);
  motorRight.run(-speed);
}

// İki motoru da durdurur.
void stopMotors() {
  motorLeft.stop();
  motorRight.stop();
}

void setup() {
  stopMotors();                           // Motorlar durarak başlasın
}

void loop() {
  // Butona basılana kadar bekle; basılınca zamanlayıcı başlar.
  if (!running) {
    if (isPressed()) {
      running = true;
      lastTurn = millis();
    }
    delay(POLL_MS);
    return;
  }
  // millis, kart açıldığından beri geçen süreyi verir. Son dönüşten beri yeterince süre geçtiyse
  // robot yeniden döner.
  if (millis() - lastTurn >= INTERVAL_MS) {
    lastTurn = millis();
    turnRight(TURN_SPEED);
    delay(TURN_MS);
    stopMotors();
  }
  delay(POLL_MS);
}
