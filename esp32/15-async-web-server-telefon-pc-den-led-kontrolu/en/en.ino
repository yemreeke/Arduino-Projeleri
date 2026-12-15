// ─────────────────────────────────────────
//   BlueGrays · bluegrays.com
//   ESP32 Asynchronous Web Server (with IP Display on LCD)
// ─────────────────────────────────────────
// The ESP32 runs an asynchronous web server. Open its IP address from a
// phone or computer on the same Wi-Fi and switch the LED with the ON/OFF
// buttons. The I2C LCD shows the IP address on the top row and the LED
// state on the bottom row.
//
// Pins:
//   GPIO 5  -> LED (with a 220 ohm resistor, cathode to GND)
//   GPIO 21 -> LCD SDA
//   GPIO 22 -> LCD SCL
//   LCD VCC -> VIN (5V), GND -> GND

#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <WiFi.h>
#include <AsyncTCP.h>
#include <ESPAsyncWebServer.h>

// Wi-Fi credentials (Wokwi default). Use your own network on real hardware
const char* WIFI_SSID = "Wokwi-GUEST";
const char* WIFI_PASS = "";

// Pin definitions
#define LED_PIN 5

bool ledState = false;                 // Is the LED on
AsyncWebServer server(80);             // Web server on port 80
LiquidCrystal_I2C lcd(0x27, 16, 2);    // Address 0x27, 16x2

// Refreshes the LCD: IP and LED state
void updateLcd() {
  lcd.clear();
  lcd.setCursor(0, 0);
  // Skip "IP:" when the IP is over 13 chars
  String ip = WiFi.localIP().toString();
  if (ip.length() <= 13) lcd.print("IP:");
  lcd.print(ip);
  lcd.setCursor(0, 1);
  lcd.print(ledState ? "LED: ON     " : "LED: OFF    ");
}

// HTML page, stored in flash (PROGMEM). processor() fills the %STATE% placeholder
const char INDEX_HTML[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html lang="en">
<head>
<meta charset="utf-8">
<meta name="viewport" content="width=device-width,initial-scale=1">
<title>BlueGrays LED Control</title>
<style>
body{font-family:Arial;text-align:center;padding:20px;background:#1a1a2e;color:#fff}
h1{color:#4ea8de}
.state{font-size:28px;margin:30px}
button{padding:18px 40px;font-size:18px;margin:8px;border:none;border-radius:8px;cursor:pointer;color:#fff}
.on{background:#2ecc71}.off{background:#e74c3c}
</style>
</head>
<body>
<h1>BlueGrays LED Control</h1>
<div class="state">LED: %STATE%</div>
<a href="/on"><button class="on">ON</button></a>
<a href="/off"><button class="off">OFF</button></a>
</body>
</html>
)rawliteral";

// Replaces %STATE% in the page with the LED state
String processor(const String& var) {
  if (var == "STATE") return ledState ? "ON" : "OFF";
  return String();
}

void setup() {
  pinMode(LED_PIN, OUTPUT);
  digitalWrite(LED_PIN, LOW);

  // V1 default I2C: SDA=21 SCL=22
  Wire.begin(21, 22);
  lcd.init();
  lcd.backlight();

  // Splash screen, 3 s
  lcd.setCursor(3, 0);
  lcd.print("BlueGrays");
  lcd.setCursor(2, 1);
  lcd.print("WebServer v1");
  delay(3000);
  lcd.clear();

  // Connect to Wi-Fi, wait until connected
  lcd.setCursor(0, 0);
  lcd.print("Connecting WiFi");
  lcd.setCursor(0, 1);
  lcd.print("Please wait...");

  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASS);
  while (WiFi.status() != WL_CONNECTED) delay(500);

  // Routes: "/" page, "/on" on, "/off" off
  server.on("/", HTTP_GET, [](AsyncWebServerRequest *r) {
    r->send_P(200, "text/html", INDEX_HTML, processor);
  });

  server.on("/on", HTTP_GET, [](AsyncWebServerRequest *r) {
    ledState = true;
    digitalWrite(LED_PIN, HIGH);
    updateLcd();
    r->redirect("/");
  });

  server.on("/off", HTTP_GET, [](AsyncWebServerRequest *r) {
    ledState = false;
    digitalWrite(LED_PIN, LOW);
    updateLcd();
    r->redirect("/");
  });

  // Start the server, show the IP on the LCD
  server.begin();
  updateLcd();
}

void loop() {
  // The async server runs in the background
  delay(100);
}
