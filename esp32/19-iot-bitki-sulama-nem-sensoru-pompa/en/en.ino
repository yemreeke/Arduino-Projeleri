// ─────────────────────────────────────────
//   BlueGrays · bluegrays.com
//   ESP32 IoT Plant Watering (Soil Sensor + Pump)
// ─────────────────────────────────────────
// The "Soil moisture + pump" IoT template from the BlueGrays app: the soil
// moisture sensor measures every 2 seconds and sends the value to the app,
// the relay starts the pump when the moisture drops below the watering
// threshold and stops it 10 points above it; you can also control the pump
// and the threshold from your phone. Ohmi prepares the real code in the
// app with your own device key (Workshop › Devices › Add a device); the
// code here is an example, the device key and Wi-Fi details are
// placeholders. Library Manager: BlueGraysIoT (with its dependencies). The
// board only joins 2.4 GHz Wi-Fi networks. The relay switches on LOW.
// Safety: power the pump from its own battery holder (4 x AA), not from
// the board; keep the board, relay and batteries away from water in a
// closed box; never run the pump dry.
//
// Pins:
//   GPIO34 -> Soil moisture sensor AO
//   3V3, GND -> Soil moisture sensor VCC, GND
//   GPIO26 -> Relay module IN
//   5V, GND -> Relay module VCC, GND
//   Relay COM -> battery holder (+), NO -> pump (+), pump (-) -> battery holder (-); the pump
//   runs on its own 4 x AA
//   Pico W: moisture sensor AO GP26, relay IN GP15

/*
 * Soil moisture + pump · BlueGrays IoT
 * BlueGrays · bluegrays.com
 * Do not share this code: it contains your device key and Wi-Fi password.
 */

#include <BlueGraysIoT.h>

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
const int SOIL_PIN = 34;
const int SOIL_DRY = 3200;  // reading in dry soil
const int SOIL_WET = 1300;  // reading in wet soil
int threshold = 30; bool pump = false; unsigned long lastReadMs = 0;

void setup() {
  Serial.begin(115200);
  setRelay(false);
  analogReadResolution(12);
  bg.onSwitch("pompa", [](bool on) { pump = on; setRelay(on); });
  bg.onNumber("esik", [](float v) { threshold = (int)v; });
  bg.setDeadband("toprak", 1.0);
  bg.setDebug(Serial);
  bg.setLanguage(BG_LANG_EN);
  bg.begin(WIFI_NAME, WIFI_PASSWORD);
}

void loop() {
  bg.loop();  // avoid long delay() calls here
  if (millis() - lastReadMs >= 2000) {
    lastReadMs = millis();
    int pct = constrain(map(analogRead(SOIL_PIN), SOIL_DRY, SOIL_WET, 0, 100), 0, 100);
    bg.send("toprak", pct);
    // Turn the pump on below the threshold, off 10 points above it
    if (pct < threshold && !pump) { pump = true; setRelay(true); bg.send("pompa", true); }
    if (pct > threshold + 10 && pump) { pump = false; setRelay(false); bg.send("pompa", false); }
  }
}
