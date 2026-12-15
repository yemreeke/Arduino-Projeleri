// ─────────────────────────────────────────
//   BlueGrays · bluegrays.com
//   ESP32 IoT Curtain Opener (SG90 Servo)
// ─────────────────────────────────────────
// The "Servo curtain" IoT template from the BlueGrays app: the Curtain
// angle setting in the app (+ and − buttons) turns the SG90 servo to any
// angle between 0 and 180 degrees, so you can open and close a model
// curtain, a blind's tilt rod or a small lid from your phone. Ohmi
// prepares the real code in the app with your own device key (Workshop ›
// Devices › Add a device); the code here is an example, the device key and
// Wi-Fi details are placeholders. Library Manager: BlueGraysIoT (with its
// dependencies) and ESP32Servo. The board only joins 2.4 GHz Wi-Fi
// networks. The SG90 is a small servo; a real curtain needs a stronger
// servo with its own 5 V supply, and keep your fingers away from the
// moving arm.
//
// Pins:
//   GPIO18 -> Servo signal (orange)
//   5V, GND -> Servo V+ (red), GND (brown)
//   Pico W: servo signal GP17

/*
 * Servo curtain · BlueGrays IoT
 * BlueGrays · bluegrays.com
 * Do not share this code: it contains your device key and Wi-Fi password.
 */

#include <BlueGraysIoT.h>
#include <ESP32Servo.h>  // Library Manager: 'ESP32Servo'

const char *DEVICE_KEY = "YOUR_DEVICE_KEY";
const char *WIFI_NAME = "YOUR_WIFI_NAME";
const char *WIFI_PASSWORD = "YOUR_WIFI_PASSWORD";

BlueGraysIoT bg(DEVICE_KEY);

const int SERVO_PIN = 18;
Servo servo;

void setup() {
  Serial.begin(115200);
  servo.attach(SERVO_PIN);
  bg.onNumber("aci", [](float v) { servo.write((int)v); });
  bg.setDebug(Serial);
  bg.setLanguage(BG_LANG_EN);
  bg.begin(WIFI_NAME, WIFI_PASSWORD);
}

void loop() {
  bg.loop();  // avoid long delay() calls here
}
