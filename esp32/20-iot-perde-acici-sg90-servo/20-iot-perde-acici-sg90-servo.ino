// ─────────────────────────────────────────
//   BlueGrays · bluegrays.com
//   ESP32 IoT Perde Açıcı (SG90 Servo)
// ─────────────────────────────────────────
// BlueGrays uygulamasındaki "Servo ile perde" IoT şablonu: uygulamadaki
// Perde açısı ayarı (+ ve − düğmeleri) SG90 servoyu 0-180 derece arasında
// istediğin açıya çevirir; maket bir perdeyi, jaluzi çubuğunu ya da küçük
// bir kapağı telefondan açıp kapatırsın. Gerçek kodu uygulamada Ohmi senin
// cihaz anahtarınla hazırlar (Atölyem › Cihazlarım › Yeni cihaz ekle);
// buradaki kod örnektir, cihaz anahtarı ve Wi-Fi bilgileri yer tutucudur.
// Kütüphane Yöneticisi: BlueGraysIoT (bağımlılıklarıyla) ve ESP32Servo.
// Kart yalnız 2,4 GHz Wi-Fi ağlarına bağlanır. SG90 küçük bir servodur;
// gerçek bir perde için daha güçlü bir servo ve ayrı bir 5 V besleme
// gerekir, servonun dönen koluna parmak sokma.
//
// Pinler:
//   GPIO18 -> Servo sinyal (turuncu)
//   5V, GND -> Servo V+ (kırmızı), GND (kahverengi)
//   Pico W: servo sinyal GP17

/*
 * Servo ile perde · BlueGrays IoT
 * BlueGrays · bluegrays.com
 * Bu kodu paylaşma: içinde cihaz anahtarın ve Wi-Fi şifren var.
 */

#include <BlueGraysIoT.h>
#include <ESP32Servo.h>  // Kütüphane Yöneticisi: 'ESP32Servo'

const char *DEVICE_KEY = "CIHAZ_ANAHTARIN";
const char *WIFI_NAME = "WIFI_ADIN";
const char *WIFI_PASSWORD = "WIFI_SIFREN";

BlueGraysIoT bg(DEVICE_KEY);

const int SERVO_PIN = 18;
Servo servo;

void setup() {
  Serial.begin(115200);
  servo.attach(SERVO_PIN);
  bg.onNumber("aci", [](float v) { servo.write((int)v); });
  bg.setDebug(Serial);
  bg.setLanguage(BG_LANG_TR);
  bg.begin(WIFI_NAME, WIFI_PASSWORD);
}

void loop() {
  bg.loop();  // burada uzun delay() kullanma
}
