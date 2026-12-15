// ─────────────────────────────────────────
//   BlueGrays · bluegrays.com
//   mBot ile Çizgide Dur: Siyah Çizgiyi Görünce Fren
// ─────────────────────────────────────────
// Butona basınca mBot düz ileri gider ve altındaki çizgi sensörü siyah bir
// çizgi görür görmez durur. Çizgi yoksa beş saniye sonra kendiliğinden
// durur.
//
// Pinler:
//   M1 (D6, D7) -> Sol motor
//   M2 (D5, D4) -> Sağ motor
//   PORT_2 (D9, D10) -> Çizgi sensörü
//   A7 -> Kart üstü buton

#include <MeMCore.h>

const uint8_t PIN_BUTTON = A7;            // Kart üstü buton

// ============ AYARLAR ============
const int SPEED = 100;                    // Motor hızı, 0-255
const unsigned long MAX_DRIVE_MS = 5000;  // Çizgi yoksa en uzun sürüş (ms)
const unsigned long LINE_READ_MS = 5;     // Çizgiye bakma aralığı (ms)
const unsigned long START_DELAY_MS = 1000; // Butondan sonra bekleme (ms)
const int PRESS_LIMIT = 100;              // Bu değerin altı basılı demek
const unsigned long POLL_MS = 20;         // Butona bakma aralığı (ms)

MeDCMotor motorLeft(M1);                  // Sol motor
MeDCMotor motorRight(M2);                 // Sağ motor
MeLineFollower lineFollower(PORT_2);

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

// İki motoru da durdurur.
void stopMotors() {
  motorLeft.stop();
  motorRight.stop();
}

// İki sensörden en az biri siyah çizgiyi görüyorsa true döner. Sensör siyahta 0, beyazda 1 okur.
bool onLine() {
  return lineFollower.readSensors() != S1_OUT_S2_OUT;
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
  forward(SPEED);
  unsigned long startTime = millis();
  // Çizgi görülene ya da süre dolana kadar sürmeye devam et.
  while (!onLine() && millis() - startTime < MAX_DRIVE_MS) {
    delay(LINE_READ_MS);
  }
  stopMotors();
}
