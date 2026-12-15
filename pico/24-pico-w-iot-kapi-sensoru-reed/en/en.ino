// ─────────────────────────────────────────
//   BlueGrays · bluegrays.com
//   Pico W IoT Door Sensor (Reed Switch)
// ─────────────────────────────────────────
// The "Door / window" IoT template from the BlueGrays app: see on your
// phone whether a door or window is open or closed, with a reed switch and
// a magnet. Ohmi prepares the real code in the app with your own device
// key (Workshop › Devices › Add a device); the code here is an example,
// the device key and Wi-Fi details are placeholders. Board package:
// Raspberry Pi Pico (Earle Philhower). Library Manager: BlueGraysIoT (with
// its dependencies). The board only joins 2.4 GHz Wi-Fi networks. With the
// magnet close, the reed closes and the door counts as closed.
//
// Pins:
//   GP14 -> One leg of the reed switch
//   GND -> Other leg of the reed switch
//   ESP32: reed GPIO27

/*
 * Door / window · BlueGrays IoT
 * BlueGrays · bluegrays.com
 * Do not share this code: it contains your device key and Wi-Fi password.
 */

#include <BlueGraysIoT.h>

const char *DEVICE_KEY = "YOUR_DEVICE_KEY";
const char *WIFI_NAME = "YOUR_WIFI_NAME";
const char *WIFI_PASSWORD = "YOUR_WIFI_PASSWORD";

BlueGraysIoT bg(DEVICE_KEY);

const int REED_PIN = 14;
bool lastRaw = false, stableOpen = false;
unsigned long changedAtMs = 0;

void setup() {
  Serial.begin(115200);
  pinMode(REED_PIN, INPUT_PULLUP);
  bg.setDebug(Serial);
  bg.setLanguage(BG_LANG_EN);
  bg.begin(WIFI_NAME, WIFI_PASSWORD);
}

void loop() {
  bg.loop();  // avoid long delay() calls here
  bool raw = digitalRead(REED_PIN) == HIGH;
  if (raw != lastRaw) { lastRaw = raw; changedAtMs = millis(); }
  if (millis() - changedAtMs > 50) stableOpen = raw;
  bg.send("kapi", stableOpen ? "acik" : "kapali");
}
