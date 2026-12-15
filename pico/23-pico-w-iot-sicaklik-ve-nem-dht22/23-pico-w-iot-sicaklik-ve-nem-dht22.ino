// ─────────────────────────────────────────
//   BlueGrays · bluegrays.com
//   Pico W IoT Sıcaklık ve Nem (DHT22)
// ─────────────────────────────────────────
// BlueGrays uygulamasındaki "Sıcaklık ve nem" IoT şablonu: DHT22 odanın
// sıcaklığını ve nemini 2 saniyede bir uygulamaya gönderir, değerler
// grafikte birikir. Gerçek kodu uygulamada Ohmi senin cihaz anahtarınla
// hazırlar (Atölyem › Cihazlarım › Yeni cihaz ekle); buradaki kod
// örnektir, cihaz anahtarı ve Wi-Fi bilgileri yer tutucudur. Kart paketi:
// Raspberry Pi Pico (Earle Philhower). Kütüphane Yöneticisi: BlueGraysIoT
// (bağımlılıklarıyla). Kart yalnız 2,4 GHz Wi-Fi ağlarına bağlanır.
//
// Pinler:
//   GP16 -> DHT22 OUT (veri)
//   3V3, GND -> DHT22 VCC, GND
//   ESP32: DHT22 OUT GPIO4

/*
 * Sıcaklık ve nem · BlueGrays IoT
 * BlueGrays · bluegrays.com
 * Bu kodu paylaşma: içinde cihaz anahtarın ve Wi-Fi şifren var.
 */

#include <BlueGraysIoT.h>
#include <DHT.h>

const char *DEVICE_KEY = "CIHAZ_ANAHTARIN";
const char *WIFI_NAME = "WIFI_ADIN";
const char *WIFI_PASSWORD = "WIFI_SIFREN";

BlueGraysIoT bg(DEVICE_KEY);

DHT dht(16, DHT22);
unsigned long lastReadMs = 0;

void setup() {
  Serial.begin(115200);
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
