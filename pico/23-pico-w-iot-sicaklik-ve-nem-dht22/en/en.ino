// ─────────────────────────────────────────
//   BlueGrays · bluegrays.com
//   Pico W IoT Temperature and Humidity (DHT22)
// ─────────────────────────────────────────
// The "Temperature and humidity" IoT template from the BlueGrays app: the
// DHT22 sends the room temperature and humidity to the app every 2
// seconds, and the values build up in a chart. Ohmi prepares the real code
// in the app with your own device key (Workshop › Devices › Add a device);
// the code here is an example, the device key and Wi-Fi details are
// placeholders. Board package: Raspberry Pi Pico (Earle Philhower).
// Library Manager: BlueGraysIoT (with its dependencies). The board only
// joins 2.4 GHz Wi-Fi networks.
//
// Pins:
//   GP16 -> DHT22 OUT (data)
//   3V3, GND -> DHT22 VCC, GND
//   ESP32: DHT22 OUT GPIO4

/*
 * Temperature and humidity · BlueGrays IoT
 * BlueGrays · bluegrays.com
 * Do not share this code: it contains your device key and Wi-Fi password.
 */

#include <BlueGraysIoT.h>
#include <DHT.h>

const char *DEVICE_KEY = "YOUR_DEVICE_KEY";
const char *WIFI_NAME = "YOUR_WIFI_NAME";
const char *WIFI_PASSWORD = "YOUR_WIFI_PASSWORD";

BlueGraysIoT bg(DEVICE_KEY);

DHT dht(16, DHT22);
unsigned long lastReadMs = 0;

void setup() {
  Serial.begin(115200);
  dht.begin();
  bg.setDeadband("sicaklik", 0.1);
  bg.setDeadband("nem", 1.0);
  bg.setDebug(Serial);
  bg.setLanguage(BG_LANG_EN);
  bg.begin(WIFI_NAME, WIFI_PASSWORD);
}

void loop() {
  bg.loop();  // avoid long delay() calls here
  if (millis() - lastReadMs >= 2000) {
    lastReadMs = millis();
    bg.send("sicaklik", dht.readTemperature());
    bg.send("nem", dht.readHumidity());
  }
}
