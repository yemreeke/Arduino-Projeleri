// ─────────────────────────────────────────
//   BlueGrays · bluegrays.com
//   Pico W IoT Kapı Sensörü (Reed)
// ─────────────────────────────────────────
// BlueGrays uygulamasındaki "Kapı / pencere" IoT şablonu: reed anahtar ve
// mıknatısla kapının ya da pencerenin açık mı kapalı mı olduğunu
// telefondan görürsün. Gerçek kodu uygulamada Ohmi senin cihaz anahtarınla
// hazırlar (Atölyem › Cihazlarım › Yeni cihaz ekle); buradaki kod
// örnektir, cihaz anahtarı ve Wi-Fi bilgileri yer tutucudur. Kart paketi:
// Raspberry Pi Pico (Earle Philhower). Kütüphane Yöneticisi: BlueGraysIoT
// (bağımlılıklarıyla). Kart yalnız 2,4 GHz Wi-Fi ağlarına bağlanır.
// Mıknatıs yakındayken reed kapanır, kapı kapalı sayılır.
//
// Pinler:
//   GP14 -> Reed anahtarın bir ucu
//   GND -> Reed anahtarın öbür ucu
//   ESP32: reed GPIO27

/*
 * Kapı / pencere · BlueGrays IoT
 * BlueGrays · bluegrays.com
 * Bu kodu paylaşma: içinde cihaz anahtarın ve Wi-Fi şifren var.
 */

#include <BlueGraysIoT.h>

const char *DEVICE_KEY = "CIHAZ_ANAHTARIN";
const char *WIFI_NAME = "WIFI_ADIN";
const char *WIFI_PASSWORD = "WIFI_SIFREN";

BlueGraysIoT bg(DEVICE_KEY);

const int REED_PIN = 14;
bool lastRaw = false, stableOpen = false;
unsigned long changedAtMs = 0;

void setup() {
  Serial.begin(115200);
  pinMode(REED_PIN, INPUT_PULLUP);
  bg.setDebug(Serial);
  bg.setLanguage(BG_LANG_TR);
  bg.begin(WIFI_NAME, WIFI_PASSWORD);
}

void loop() {
  bg.loop();  // burada uzun delay() kullanma
  bool raw = digitalRead(REED_PIN) == HIGH;
  if (raw != lastRaw) { lastRaw = raw; changedAtMs = millis(); }
  if (millis() - changedAtMs > 50) stableOpen = raw;
  bg.send("kapi", stableOpen ? "acik" : "kapali");
}
