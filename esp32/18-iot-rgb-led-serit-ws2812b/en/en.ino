// ─────────────────────────────────────────
//   BlueGrays · bluegrays.com
//   ESP32 IoT RGB LED Strip (WS2812B)
// ─────────────────────────────────────────
// The "RGB LED strip" IoT template from the BlueGrays app: change the
// light, color, brightness and effect (solid, rainbow, breathe, blink, color cycle) of
// a 30-LED WS2812B strip from your phone. Ohmi prepares the real code in
// the app with your own device key (Workshop › Devices › Add a device);
// the code here is an example, the device key and Wi-Fi details are
// placeholders. Library Manager: BlueGraysIoT (with its dependencies) and
// Adafruit NeoPixel. The board only joins 2.4 GHz Wi-Fi networks. For 30
// LEDs at full brightness, power the strip from a separate 5 V 2 A adapter
// and join the grounds.
//
// Pins:
//   GPIO13 -> WS2812B strip DIN
//   5V, GND -> Strip 5V, GND
//   Pico W: strip DIN GP2, 5V VBUS

/*
 * RGB LED strip · BlueGrays IoT
 * BlueGrays · bluegrays.com
 * Do not share this code: it contains your device key and Wi-Fi password.
 */

#include <BlueGraysIoT.h>
#include <Adafruit_NeoPixel.h>  // Library Manager: 'Adafruit NeoPixel'

const char *DEVICE_KEY = "YOUR_DEVICE_KEY";
const char *WIFI_NAME = "YOUR_WIFI_NAME";
const char *WIFI_PASSWORD = "YOUR_WIFI_PASSWORD";

BlueGraysIoT bg(DEVICE_KEY);

const int LED_COUNT = 30;
Adafruit_NeoPixel strip(LED_COUNT, 13, NEO_GRB + NEO_KHZ800);
bool isOn = false; uint8_t cr = 255, cg = 255, cb = 255; int brightness = 70; String effect = "sabit";
void paint() {
  strip.setBrightness(isOn ? map(brightness, 0, 100, 0, 255) : 0);
  for (int i = 0; i < LED_COUNT; i++) strip.setPixelColor(i, strip.gamma32(strip.Color(cr, cg, cb)));  // gamma: the LEDs match the color on screen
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
  bg.setLanguage(BG_LANG_EN);
  bg.begin(WIFI_NAME, WIFI_PASSWORD);
}

void loop() {
  bg.loop();  // avoid long delay() calls here
  if (isOn && effect == "gokkusagi") {
    static uint16_t hue = 0; hue += 64;
    for (int i = 0; i < LED_COUNT; i++) strip.setPixelColor(i, strip.gamma32(strip.ColorHSV(hue + i * 2000)));
    strip.show(); delay(5);
  } else if (isOn && effect == "nefes") {  // slowly fades out and in
    float wave = (sin(millis() / 600.0) + 1.0) / 2.0;
    strip.setBrightness((uint8_t)(map(brightness, 0, 100, 0, 255) * (0.15 + 0.85 * wave)));
    strip.show(); delay(10);
  } else if (isOn && effect == "yanip_sonme") {  // blinks every half second
    strip.setBrightness((millis() / 500) % 2 ? map(brightness, 0, 100, 0, 255) : 0);
    strip.show(); delay(10);
  } else if (isOn && effect == "renk_dongusu") {  // whole strip one color, smooth hue shift
    static uint16_t hue = 0; hue += 16;
    uint32_t c = strip.gamma32(strip.ColorHSV(hue));
    for (int i = 0; i < LED_COUNT; i++) strip.setPixelColor(i, c);
    strip.show(); delay(10);
  }
}
