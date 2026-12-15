// ─────────────────────────────────────────
//   BlueGrays · bluegrays.com
//   Pico W IoT Hareket Sayacı (PIR)
// ─────────────────────────────────────────
// BlueGrays uygulamasındaki "Hareket algılayıcı" IoT şablonu: PIR sensörü
// bir hareket görünce kart bunu anında uygulamaya bildirir, her yeni
// hareketi sayar ve sayaç uygulamada grafikte birikir; Sayacı sıfırla
// düğmesi sayacı 0'a döndürür. Gerçek kodu uygulamada Ohmi senin cihaz
// anahtarınla hazırlar (Atölyem › Cihazlarım › Yeni cihaz ekle); buradaki
// kod örnektir, cihaz anahtarı ve Wi-Fi bilgileri yer tutucudur. Kütüphane
// Yöneticisi: BlueGraysIoT (bağımlılıklarıyla). Arduino IDE'de kart olarak
// Raspberry Pi Pico W seçilir (pico paketi). Kart yalnız 2,4 GHz Wi-Fi
// ağlarına bağlanır. PIR sensörü açıldıktan sonra yaklaşık 1 dakika
// ısınır; bu sürede yanlış sayım olabilir.
//
// Pinler:
//   GP13 -> PIR sensörü OUT
//   VBUS (5V), GND -> PIR sensörü VCC, GND
//   ESP32: PIR OUT GPIO33, VCC 5V

/*
 * Hareket algılayıcı · BlueGrays IoT
 * BlueGrays · bluegrays.com
 * Bu kodu paylaşma: içinde cihaz anahtarın ve Wi-Fi şifren var.
 */

#include <BlueGraysIoT.h>

const char *DEVICE_KEY = "CIHAZ_ANAHTARIN";
const char *WIFI_NAME = "WIFI_ADIN";
const char *WIFI_PASSWORD = "WIFI_SIFREN";

BlueGraysIoT bg(DEVICE_KEY);

const int PIR_PIN = 13;
bool lastMotion = false; long counter = 0;

void setup() {
  Serial.begin(115200);
  pinMode(PIR_PIN, INPUT);
  bg.onSwitch("sifirla", [](bool on) { if (!on) return; counter = 0; bg.send("sifirla", false); });
  bg.setDebug(Serial);
  bg.setLanguage(BG_LANG_TR);
  bg.begin(WIFI_NAME, WIFI_PASSWORD);
}

void loop() {
  bg.loop();  // burada uzun delay() kullanma
  bool motion = digitalRead(PIR_PIN) == HIGH;
  if (motion && !lastMotion) counter++;
  lastMotion = motion;
  bg.send("hareket", motion);
  bg.send("sayac", counter);
}
