// ─────────────────────────────────────────
//   BlueGrays · bluegrays.com
//   mBot ile Hız Ayarı: Yavaş, Orta, Hızlı
// ─────────────────────────────────────────
// mBot'un kartındaki butona basınca robot üç farklı hızla ileri gidip geri
// gelir: önce yavaş, sonra orta, sonra hızlı. Süre hep aynıdır; hız
// arttıkça robot daha uzağa gider. Ek parça gerekmez.
//
// Pinler:
//   M1 (D6, D7) -> Sol motor
//   M2 (D5, D4) -> Sağ motor
//   A7 -> Kart üstü buton

#include <MeMCore.h>

const uint8_t PIN_BUTTON = A7;            // Kart üstü buton

// ============ AYARLAR ============
const unsigned long RUN_MS = 1000;        // Her yönde gitme süresi (ms)
const unsigned long PAUSE_MS = 500;       // Hareketler arası durma (ms)
const unsigned long START_DELAY_MS = 1000; // Butondan sonra bekleme (ms)
const int PRESS_LIMIT = 100;              // Bu değerin altı basılı demek
const unsigned long POLL_MS = 20;         // Butona bakma aralığı (ms)

// Hız tablosu (0-255): yavaş, orta, hızlı.
const int SPEEDS[] = {100, 170, 255};
const uint8_t SPEED_COUNT = sizeof(SPEEDS) / sizeof(SPEEDS[0]);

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

// Robotu düz geri sürer: iki motor da ileri gidişin tersine döner.
void backward(int speed) {
  motorLeft.run(speed);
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
  // Tablodaki her hızla aynı süre ileri git ve geri gel.
  for (uint8_t i = 0; i < SPEED_COUNT; i++) {
    forward(SPEEDS[i]);
    delay(RUN_MS);
    pauseRobot();
    backward(SPEEDS[i]);
    delay(RUN_MS);
    pauseRobot();
  }
}
