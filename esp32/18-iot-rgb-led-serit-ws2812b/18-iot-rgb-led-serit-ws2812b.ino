// ─────────────────────────────────────────
//   BlueGrays · bluegrays.com
//   ESP32 IoT RGB LED Şerit (WS2812B)
// ─────────────────────────────────────────
// BlueGrays uygulamasındaki "RGB LED şerit" IoT şablonu: 30 LED'lik
// WS2812B şeridin ışığını, rengini, parlaklığını ve efektini (sabit,
// gökkuşağı, nefes, yanıp sönme, renk döngüsü) telefondan değiştirirsin. Gerçek kodu
// uygulamada Ohmi senin cihaz anahtarınla hazırlar (Atölyem › Cihazlarım ›
// Yeni cihaz ekle); buradaki kod örnektir, cihaz anahtarı ve Wi-Fi
// bilgileri yer tutucudur. Kütüphane Yöneticisi: BlueGraysIoT
// (bağımlılıklarıyla) ve Adafruit NeoPixel. Kart yalnız 2,4 GHz Wi-Fi
// ağlarına bağlanır. Tam parlaklıkta 30 LED için şeridi ayrı bir 5 V 2 A
// adaptörden besle, GND'leri birleştir.
//
// Pinler:
//   GPIO13 -> WS2812B şerit DIN
//   5V, GND -> Şerit 5V, GND
//   Pico W: şerit DIN GP2, 5V VBUS

/*
 * RGB LED şerit · BlueGrays IoT
 * BlueGrays · bluegrays.com
 * Bu kodu paylaşma: içinde cihaz anahtarın ve Wi-Fi şifren var.
 */

#include <BlueGraysIoT.h>
#include <Adafruit_NeoPixel.h>  // Kütüphane Yöneticisi: 'Adafruit NeoPixel'

const char *DEVICE_KEY = "CIHAZ_ANAHTARIN";
const char *WIFI_NAME = "WIFI_ADIN";
const char *WIFI_PASSWORD = "WIFI_SIFREN";

BlueGraysIoT bg(DEVICE_KEY);

const int LED_COUNT = 30;
Adafruit_NeoPixel strip(LED_COUNT, 13, NEO_GRB + NEO_KHZ800);
bool isOn = false; uint8_t cr = 255, cg = 255, cb = 255; int brightness = 70; String effect = "sabit";
void paint() {
  strip.setBrightness(isOn ? map(brightness, 0, 100, 0, 255) : 0);
  for (int i = 0; i < LED_COUNT; i++) strip.setPixelColor(i, strip.gamma32(strip.Color(cr, cg, cb)));  // gamma: LED'deki renk ekrandakine benzer
  strip.show();
}

void setup() {
  Serial.begin(115200);
  strip.begin();
  paint();
  bg.onSwitch("acik", [](bool on) { isOn = on; paint(); });
  bg.onColor("renk", [](uint8_t r, uint8_t g, uint8_t b) { cr = r; cg = g; cb = b; paint(); });
  bg.onNumber("parlaklik", [](float v) { brightness = (int)v; paint(); });
  bg.onChoice("efekt", [](const char *e) { effect = e; paint(); });
  bg.setDebug(Serial);
  bg.setLanguage(BG_LANG_TR);
  bg.begin(WIFI_NAME, WIFI_PASSWORD);
}

void loop() {
  bg.loop();  // burada uzun delay() kullanma
  if (isOn && effect == "gokkusagi") {
    static uint16_t hue = 0; hue += 64;
    for (int i = 0; i < LED_COUNT; i++) strip.setPixelColor(i, strip.gamma32(strip.ColorHSV(hue + i * 2000)));
    strip.show(); delay(5);
  } else if (isOn && effect == "nefes") {  // yavaşça sönüp yanar
    float wave = (sin(millis() / 600.0) + 1.0) / 2.0;
    strip.setBrightness((uint8_t)(map(brightness, 0, 100, 0, 255) * (0.15 + 0.85 * wave)));
    strip.show(); delay(10);
  } else if (isOn && effect == "yanip_sonme") {  // yarım saniyede bir yanıp söner
    strip.setBrightness((millis() / 500) % 2 ? map(brightness, 0, 100, 0, 255) : 0);
    strip.show(); delay(10);
  } else if (isOn && effect == "renk_dongusu") {  // tüm şerit aynı renk, yumuşak ton geçişi
    static uint16_t hue = 0; hue += 16;
    uint32_t c = strip.gamma32(strip.ColorHSV(hue));
    for (int i = 0; i < LED_COUNT; i++) strip.setPixelColor(i, c);
    strip.show(); delay(10);
  }
}
