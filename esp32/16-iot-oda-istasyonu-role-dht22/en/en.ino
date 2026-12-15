// ─────────────────────────────────────────
//   BlueGrays · bluegrays.com
//   ESP32 IoT Room Station (Relay + DHT22)
// ─────────────────────────────────────────
// The "Room station" IoT template from the BlueGrays app: switch a lamp
// from your phone with a relay while the DHT22 sends the room temperature
// and humidity to the app every 2 seconds. Ohmi prepares the real code in
// the app with your own device key (Workshop › Devices › Add a device);
// the code here is an example, the device key and Wi-Fi details are
// placeholders. Library Manager: BlueGraysIoT (with its dependencies). The
// board only joins 2.4 GHz Wi-Fi networks. The relay switches on LOW. Only
// wire a mains lamp with someone experienced; try with an LED first.
//
// Pins:
//   GPIO26 -> Relay module IN
//   5V, GND -> Relay module VCC, GND
//   Relay COM -> 5V, NO -> 220 ohm -> LED anode, LED cathode -> GND
//   GPIO4 -> DHT22 OUT (data)
//   3V3, GND -> DHT22 VCC, GND
//   Pico W: relay IN GP15, DHT22 OUT GP16

/*
 * Room station · BlueGrays IoT
 * BlueGrays · bluegrays.com
 * Do not share this code: it contains your device key and Wi-Fi password.
 */

#include <BlueGraysIoT.h>
#include <DHT.h>

const char *DEVICE_KEY = "YOUR_DEVICE_KEY";
const char *WIFI_NAME = "YOUR_WIFI_NAME";
const char *WIFI_PASSWORD = "YOUR_WIFI_PASSWORD";

BlueGraysIoT bg(DEVICE_KEY);

const int RELAY_PIN = 26;
const bool RELAY_ACTIVE_LOW = true;  // most relay modules switch on LOW
void setRelay(bool on) {
  if (RELAY_ACTIVE_LOW) {
    if (on) { pinMode(RELAY_PIN, OUTPUT); digitalWrite(RELAY_PIN, LOW); }
    else { pinMode(RELAY_PIN, INPUT); }  // off releases the pin: a 3.3 V HIGH is not enough to turn a 5 V module off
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
