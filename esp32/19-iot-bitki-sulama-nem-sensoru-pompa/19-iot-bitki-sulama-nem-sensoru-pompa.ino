// ─────────────────────────────────────────
//   BlueGrays · bluegrays.com
//   ESP32 IoT Bitki Sulama (Nem Sensörü + Pompa)
// ─────────────────────────────────────────
// BlueGrays uygulamasındaki "Toprak nemi + pompa" IoT şablonu: toprak nem
// sensörü nemi 2 saniyede bir ölçüp uygulamaya gönderir, nem sulama
// eşiğinin altına inince röle pompayı çalıştırır, eşiğin 10 puan üstüne
// çıkınca durdurur; pompayı ve eşiği telefondan da yönetirsin. Gerçek kodu
// uygulamada Ohmi senin cihaz anahtarınla hazırlar (Atölyem › Cihazlarım ›
// Yeni cihaz ekle); buradaki kod örnektir, cihaz anahtarı ve Wi-Fi
// bilgileri yer tutucudur. Kütüphane Yöneticisi: BlueGraysIoT
// (bağımlılıklarıyla). Kart yalnız 2,4 GHz Wi-Fi ağlarına bağlanır. Röle
// LOW ile çeker. Güvenlik: pompayı karttan değil ayrı bir pil yuvasından
// (4 x AA) besle; kartı, röleyi ve pilleri sudan uzak, kapalı bir kutuda
// tut; pompayı kuru çalıştırma.
//
// Pinler:
//   GPIO34 -> Toprak nem sensörü AO
//   3V3, GND -> Toprak nem sensörü VCC, GND
//   GPIO26 -> Röle modülü IN
//   5V, GND -> Röle modülü VCC, GND
//   Röle COM -> pil yuvası (+), NO -> pompa (+), pompa (-) -> pil yuvası (-); pompa 4 x AA ile
//   ayrı beslenir
//   Pico W: nem sensörü AO GP26, röle IN GP15

/*
 * Toprak nemi + pompa · BlueGrays IoT
 * BlueGrays · bluegrays.com
 * Bu kodu paylaşma: içinde cihaz anahtarın ve Wi-Fi şifren var.
 */

#include <BlueGraysIoT.h>

const char *DEVICE_KEY = "CIHAZ_ANAHTARIN";
const char *WIFI_NAME = "WIFI_ADIN";
const char *WIFI_PASSWORD = "WIFI_SIFREN";

BlueGraysIoT bg(DEVICE_KEY);

const int RELAY_PIN = 26;
const bool RELAY_ACTIVE_LOW = true;  // çoğu röle modülü LOW ile çeker
void setRelay(bool on) {
  if (RELAY_ACTIVE_LOW) {
    if (on) { pinMode(RELAY_PIN, OUTPUT); digitalWrite(RELAY_PIN, LOW); }
    else { pinMode(RELAY_PIN, INPUT); }  // kapatırken pin boşa alınır: 3,3 V HIGH, 5 V modülü kapatmaya yetmez
  } else {
    pinMode(RELAY_PIN, OUTPUT); digitalWrite(RELAY_PIN, on ? HIGH : LOW);
  }
}
const int SOIL_PIN = 34;
const int SOIL_DRY = 3200;  // kuru toprakta okunan değer
const int SOIL_WET = 1300;  // ıslak toprakta okunan değer
int threshold = 30; bool pump = false; unsigned long lastReadMs = 0;

void setup() {
  Serial.begin(115200);
  setRelay(false);
  analogReadResolution(12);
  bg.onSwitch("pompa", [](bool on) { pump = on; setRelay(on); });
  bg.onNumber("esik", [](float v) { threshold = (int)v; });
  bg.setDeadband("toprak", 1.0);
  bg.setDebug(Serial);
  bg.setLanguage(BG_LANG_TR);
  bg.begin(WIFI_NAME, WIFI_PASSWORD);
}

void loop() {
  bg.loop();  // burada uzun delay() kullanma
  if (millis() - lastReadMs >= 2000) {
    lastReadMs = millis();
    int pct = constrain(map(analogRead(SOIL_PIN), SOIL_DRY, SOIL_WET, 0, 100), 0, 100);
    bg.send("toprak", pct);
    // Eşiğin altına inince pompayı aç, 10 puan üstüne çıkınca kapat
    if (pct < threshold && !pump) { pump = true; setRelay(true); bg.send("pompa", true); }
    if (pct > threshold + 10 && pump) { pump = false; setRelay(false); bg.send("pompa", false); }
  }
}
