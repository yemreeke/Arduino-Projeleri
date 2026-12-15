// ─────────────────────────────────────────
//   BlueGrays · bluegrays.com
//   Pico W IoT Motion Counter (PIR)
// ─────────────────────────────────────────
// The "Motion detector" IoT template from the BlueGrays app: when the PIR
// sensor sees movement the board tells the app at once, counts every new
// movement, and the counter builds up in a chart in the app; the Reset
// counter button sets it back to 0. Ohmi prepares the real code in the app
// with your own device key (Workshop › Devices › Add a device); the code
// here is an example, the device key and Wi-Fi details are placeholders.
// Library Manager: BlueGraysIoT (with its dependencies). In Arduino IDE
// pick Raspberry Pi Pico W as the board (pico package). The board only
// joins 2.4 GHz Wi-Fi networks. The PIR sensor needs about 1 minute to
// warm up after power-on; it may miscount during that time.
//
// Pins:
//   GP13 -> PIR sensor OUT
//   VBUS (5V), GND -> PIR sensor VCC, GND
//   ESP32: PIR OUT GPIO33, VCC 5V

/*
 * Motion detector · BlueGrays IoT
 * BlueGrays · bluegrays.com
 * Do not share this code: it contains your device key and Wi-Fi password.
 */

#include <BlueGraysIoT.h>

const char *DEVICE_KEY = "YOUR_DEVICE_KEY";
const char *WIFI_NAME = "YOUR_WIFI_NAME";
const char *WIFI_PASSWORD = "YOUR_WIFI_PASSWORD";

BlueGraysIoT bg(DEVICE_KEY);

const int PIR_PIN = 13;
bool lastMotion = false; long counter = 0;

void setup() {
  Serial.begin(115200);
  pinMode(PIR_PIN, INPUT);
  bg.onSwitch("sifirla", [](bool on) { if (!on) return; counter = 0; bg.send("sifirla", false); });
  bg.setDebug(Serial);
  bg.setLanguage(BG_LANG_EN);
  bg.begin(WIFI_NAME, WIFI_PASSWORD);
}

void loop() {
  bg.loop();  // avoid long delay() calls here
  bool motion = digitalRead(PIR_PIN) == HIGH;
  if (motion && !lastMotion) counter++;
  lastMotion = motion;
  bg.send("hareket", motion);
  bg.send("sayac", counter);
}
