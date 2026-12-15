// ─────────────────────────────────────────
//   BlueGrays · bluegrays.com
//   mBot ile Engelden Kaçan Robot: Duvara Çarpmadan Gez
// ─────────────────────────────────────────
// Butona basınca mBot ileri gider ve ultrasonik sensörle önünü ölçer. Bir
// engel 20 santimetreden yakına gelince olduğu yerde sola döner; yol 35
// santimetreden uzun açılınca yeniden ileri gider. Ek parça gerekmez;
// durdurmak için güç anahtarını kapat.
//
// Pinler:
//   M1 (D6, D7) -> Sol motor
//   M2 (D5, D4) -> Sağ motor
//   PORT_3 (A3) -> Ultrasonik sensör
//   A7 -> Kart üstü buton

#include <MeMCore.h>

const uint8_t PIN_BUTTON = A7;            // Kart üstü buton

// ============ AYARLAR ============
const int SPEED = 130;                    // Düz gidiş hızı, 0-255
const int TURN_SPEED = 110;               // Dönüş hızı, 0-255
const float SAFE_CM = 20;                 // Bundan yakınsa dön (cm)
const float CLEAR_CM = 35;                // Bundan uzunsa yol açık (cm)
const unsigned long EXTRA_TURN_MS = 150;  // Gövde de geçsin diye biraz daha dön (ms)
const unsigned long READ_MS = 30;         // Ölçüm aralığı (ms)
const unsigned long START_DELAY_MS = 1000; // Butondan sonra bekleme (ms)
const int PRESS_LIMIT = 100;              // Bu değerin altı basılı demek
const unsigned long POLL_MS = 20;         // Butona bakma aralığı (ms)

MeDCMotor motorLeft(M1);                  // Sol motor
MeDCMotor motorRight(M2);                 // Sağ motor
MeUltrasonicSensor ultrasonic(PORT_3);
bool running = false;                     // Robot sürüyor mu

// Butona basılıysa true döner. Buton A7'yi GND'ye çeker, bu yüzden basılıyken okunan değer
// küçüktür.
bool isPressed() {
  return analogRead(PIN_BUTTON) < PRESS_LIMIT;
}

// Robotu düz ileri sürer. Motorlar gövdeye ayna gibi takılıdır; bu yüzden sol motor eksi, sağ motor
// artı hızla döner.
void forward(int speed) {
  motorLeft.run(-speed);
  motorRight.run(speed);
}

// Robotu olduğu yerde sola çevirir: sağ teker ileri, sol teker geri döner.
void turnLeft(int speed) {
  motorLeft.run(speed);
  motorRight.run(speed);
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
  if (!running) {
    // Butona basılmadıysa hiçbir şey yapma, biraz sonra yeniden bak.
    if (!isPressed()) {
      delay(POLL_MS);
      return;
    }
    delay(START_DELAY_MS);                // Elini çekmen için zaman
    running = true;
  }
  float cm = ultrasonic.distanceCm();     // Mesafe, santimetre
  if (cm < SAFE_CM) {
    // Engel yakın: yol açılana kadar sola dön. Önünde hiçbir şey yokken sensör 400 verdiği için bu
    // da açık yol sayılır.
    turnLeft(TURN_SPEED);
    while (ultrasonic.distanceCm() < CLEAR_CM) {
      delay(READ_MS);
    }
    delay(EXTRA_TURN_MS);
  }
  forward(SPEED);
  delay(READ_MS);
}
