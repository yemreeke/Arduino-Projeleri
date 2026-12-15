// ─────────────────────────────────────────
//   BlueGrays · bluegrays.com
//   mBot ile Kare Çizen Robot: Döngüyle Dört Kenar
// ─────────────────────────────────────────
// mBot'un kartındaki butona basınca robot yerde bir kare çizer: bir kenar
// boyunca düz gider, olduğu yerde sağa çeyrek tur döner ve bunu dört kez
// yineler. Sonunda başladığı yere döner. Ek parça gerekmez.
//
// Pinler:
//   M1 (D6, D7) -> Sol motor
//   M2 (D5, D4) -> Sağ motor
//   A7 -> Kart üstü buton

#include <MeMCore.h>

const uint8_t PIN_BUTTON = A7;            // Kart üstü buton

// ============ AYARLAR ============
const uint8_t SIDES = 4;                  // Kenar sayısı
const int SPEED = 150;                    // Düz gidiş hızı, 0-255
const int TURN_SPEED = 100;               // Dönüş hızı, 0-255
const unsigned long SIDE_MS = 1500;       // Bir kenarı gitme süresi (ms)
const unsigned long TURN_MS = 455;        // Çeyrek dönüş süresi (ms)
const unsigned long PAUSE_MS = 300;       // Hareketler arası durma (ms)
const unsigned long START_DELAY_MS = 1000; // Butondan sonra bekleme (ms)
const int PRESS_LIMIT = 100;              // Bu değerin altı basılı demek
const unsigned long POLL_MS = 20;         // Butona bakma aralığı (ms)

MeDCMotor motorLeft(M1);                  // Sol motor
MeDCMotor motorRight(M2);                 // Sağ motor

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

// Motorları durdurur ve kısa bir süre bekler.
void pauseRobot() {
  stopMotors();
  delay(PAUSE_MS);
}

void setup() {
  stopMotors();                           // Motorlar durarak başlasın
}

void loop() {
  // Butona basılmadıysa hiçbir şey yapma, biraz sonra yeniden bak.
  if (!isPressed()) {
    delay(POLL_MS);
    return;
  }
  delay(START_DELAY_MS);                  // Elini çekmen için zaman
  // Kare: her kenar için önce düz git, sonra sağa dön.
  for (uint8_t side = 0; side < SIDES; side++) {
    forward(SPEED);
    delay(SIDE_MS);
    pauseRobot();
    turnRight(TURN_SPEED);
    delay(TURN_MS);
    pauseRobot();
  }
}
