// ─────────────────────────────────────────
//   BlueGrays · bluegrays.com
//   ESP32 IoT Oda İstasyonu (Röle + DHT22)
// ─────────────────────────────────────────
// BlueGrays uygulamasındaki "Oda istasyonu" IoT şablonu: röle ile lambayı
// telefondan açıp kapatırsın, DHT22 odanın sıcaklığını ve nemini 2
// saniyede bir uygulamaya gönderir. Gerçek kodu uygulamada Ohmi senin
// cihaz anahtarınla hazırlar (Atölyem › Cihazlarım › Yeni cihaz ekle);
// buradaki kod örnektir, cihaz anahtarı ve Wi-Fi bilgileri yer tutucudur.
// Kütüphane Yöneticisi: BlueGraysIoT (bağımlılıklarıyla). Kart yalnız 2,4
// GHz Wi-Fi ağlarına bağlanır. Röle LOW ile çeker. 220 V lambayı yalnız bu
// işi bilen biriyle bağla; önce LED ile dene.
//
// Pinler:
//   GPIO26 -> Röle modülü IN
//   5V, GND -> Röle modülü VCC, GND
//   Röle COM -> 5V, NO -> 220 ohm -> LED anot, LED katot -> GND
//   GPIO4 -> DHT22 OUT (veri)
//   3V3, GND -> DHT22 VCC, GND
//   Pico W: röle IN GP15, DHT22 OUT GP16

/*
 * Oda istasyonu · BlueGrays IoT
 * BlueGrays · bluegrays.com
 * Bu kodu paylaşma: içinde cihaz anahtarın ve Wi-Fi şifren var.
 */

#include <BlueGraysIoT.h>
#include <DHT.h>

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
DHT dht(4, DHT22);
unsigned long lastReadMs = 0;

void setup() {
  Serial.begin(115200);
  setRelay(false);
  bg.onSwitch("lamba", setRelay);
  dht.begin();
  bg.setDeadband("sicaklik", 0.1);
  bg.setDeadband("nem", 1.0);
  bg.setDebug(Serial);
  bg.setLanguage(BG_LANG_TR);
  bg.begin(WIFI_NAME, WIFI_PASSWORD);
}

void loop() {
  bg.loop();  // burada uzun delay() kullanma
  if (millis() - lastReadMs >= 2000) {
    lastReadMs = millis();
    bg.send("sicaklik", dht.readTemperature());
    bg.send("nem", dht.readHumidity());
  }
}
