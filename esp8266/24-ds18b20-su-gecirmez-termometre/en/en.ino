// ─────────────────────────────────────────
//   BlueGrays · bluegrays.com
//   ESP8266 Waterproof Thermometer: Tea, Aquarium and Bath Water Temperature with a DS18B20 Probe on an OLED and Your Phone
// ─────────────────────────────────────────
// The NodeMCU measures the temperature of your tea, an aquarium or bath
// water with a waterproof DS18B20 probe. The temperature shows up in big
// digits on a 0.96 inch OLED screen, with the lowest and the highest value
// since start-up below it. The same data is refreshed every second on a
// web page in your home Wi-Fi.
//
// Pins:
//   D5 (GPIO14) -> DS18B20 DATA, 4.7 kOhm
//   3V3         -> DS18B20 VCC, 4.7 kOhm, OLED VCC
//   GND         -> DS18B20 GND, OLED GND
//   D1 (GPIO5)  -> OLED SCL
//   D2 (GPIO4)  -> OLED SDA

#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <OneWire.h>
#include <DallasTemperature.h>

// ============ WI-FI NETWORK ============
// Write the name and password of your own network inside the quotes. The ESP8266 only joins 2.4 GHz
// networks.
const char *const WIFI_SSID = "YOUR_WIFI_NAME";
const char *const WIFI_PASSWORD = "YOUR_WIFI_PASSWORD";
const unsigned long WIFI_HINT_MS = 20000; // Time until the hint (ms)

// ============ PINS ============
// The DS18B20 talks over a single data wire (1-Wire). The probe's red wire is VCC, the black one
// GND and the yellow one DATA. Without the 4.7 kOhm resistor pulling DATA up to 3V3 the sensor is
// not found or reads -127.
const uint8_t PIN_PROBE = D5;             // GPIO14
const uint8_t PIN_SDA = D2;               // GPIO4
const uint8_t PIN_SCL = D1;               // GPIO5
const uint8_t OLED_ADDRESS = 0x3C;
const int SCREEN_WIDTH = 128;             // pixels
const int SCREEN_HEIGHT = 64;             // pixels

// ============ MEASUREMENT ============
// A 12-bit reading takes 750 ms. The code does not wait: it starts a reading, collects the result
// one second later and starts the next one right away.
const unsigned long READ_MS = 1000;       // ms

// ============ PAGE TEXTS ============
const char TEXT_TITLE[] = "Waterproof Thermometer";
const char TEXT_NOT_FOUND[] = "Page not found";

// ============ WEB PAGE ============
// The fixed top of the page: UTF-8 encoding, a phone-friendly width and the looks (CSS).
const char PAGE_HEAD[] = R"rawliteral(<!DOCTYPE html><html><head><meta charset="utf-8">
<meta name="viewport" content="width=device-width,initial-scale=1"><title>ESP8266</title>
<style>
body{margin:0;padding:28px 20px;background:#0f172a;color:#f8fafc;font-family:sans-serif;
text-align:center}
h1{font-size:24px;margin:0 0 24px}
p{font-size:72px;font-weight:bold;margin:0 0 20px;color:#fb923c}
p.m{font-size:32px;color:#94a3b8}
b{color:#38bdf8}
i{font-style:normal;color:#f87171}
</style></head><body>)rawliteral";

// The script of the page: every second it asks the board for /value and gets a short text like 64.5
// 21.3 78.1: the temperature, the lowest and the highest value. When the sensor cannot be read the
// answer is a dash.
const char PAGE_SCRIPT[] = R"rawliteral(<script>
setInterval(function(){
fetch('/value').then(function(r){return r.text()}).then(function(t){
var p=t.split(' ');
document.getElementById('t').textContent=p[0];
document.getElementById('n').textContent=p[1]||'-';
document.getElementById('x').textContent=p[2]||'-';
})},1000);
</script></body></html>)rawliteral";

ESP8266WebServer server(80);              // Port 80: the web default
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);
OneWire oneWire(PIN_PROBE);
DallasTemperature probe(&oneWire);
float temperature = 0;                    // C
float lowest = 0;                         // C
float highest = 0;                        // C
bool sensorOk = false;
bool hasRange = false;
unsigned long lastRequest = 0;
bool wifiUp = false;
bool hintDone = false;

// Draws the whole screen: the big temperature in the middle, the lowest value with a down arrow and
// the highest with an up arrow below. A question mark replaces the temperature when the sensor
// cannot be read.
void drawScreen() {
  display.clearDisplay();
  display.setTextSize(1);
  display.setCursor(0, 0);
  display.print("DS18B20");
  display.setTextSize(3);
  display.setCursor(0, 18);
  if (sensorOk) {
    display.print(temperature, 1);
  } else {
    display.print("?");
  }
  display.setTextSize(2);
  display.setCursor(104, 18);
  display.write(247);
  display.print("C");
  if (hasRange) {
    display.fillTriangle(0, 52, 8, 52, 4, 60, SSD1306_WHITE);
    display.setTextSize(1);
    display.setCursor(12, 53);
    display.print(lowest, 1);
    display.fillTriangle(66, 60, 74, 60, 70, 52, SSD1306_WHITE);
    display.setCursor(78, 53);
    display.print(highest, 1);
  }
  display.display();
}

// Every second it collects the result of the previous reading and starts a new one. When the sensor
// is missing or a wire is loose the library returns -127; that value is never shown.
void readSensor() {
  if (millis() - lastRequest < READ_MS) {
    return;
  }
  float t = probe.getTempCByIndex(0);
  probe.requestTemperatures();
  lastRequest = millis();
  if (t == DEVICE_DISCONNECTED_C) {
    if (sensorOk) {
      Serial.println("Sensor read failed");
    }
    sensorOk = false;
    drawScreen();
    return;
  }
  sensorOk = true;
  temperature = t;
  // The first valid reading is the start of both the lowest and the highest value.
  if (!hasRange || t < lowest) {
    lowest = t;
  }
  if (!hasRange || t > highest) {
    highest = t;
  }
  hasRange = true;
  Serial.print("Temperature: ");
  Serial.print(temperature, 1);
  Serial.println(" C");
  drawScreen();
}

// Joins the three values into one text: 64.5 21.3 78.1. A dash when the sensor cannot be read.
String valueText() {
  if (!sensorOk) {
    return "-";
  }
  String text = String(temperature, 1);
  text += " ";
  text += String(lowest, 1);
  text += " ";
  text += String(highest, 1);
  return text;
}

// Builds the page with the current values and sends it to the browser; the script keeps it up to
// date after that.
void sendPage() {
  String html = PAGE_HEAD;
  html += "<h1>";
  html += TEXT_TITLE;
  html += "</h1><p><span id=\"t\">";
  html += sensorOk ? String(temperature, 1) : String("-");
  html += "</span> &deg;C</p><p class=\"m\"><b>&darr;</b> <span id=\"n\">";
  html += sensorOk ? String(lowest, 1) : String("-");
  html += "</span> &nbsp; <i>&uarr;</i> <span id=\"x\">";
  html += sensorOk ? String(highest, 1) : String("-");
  html += "</span></p>";
  html += PAGE_SCRIPT;
  // The browser must not keep a copy of the page; every tap has to reach the board.
  server.sendHeader("Cache-Control", "no-store");
  server.send(200, "text/html; charset=utf-8", html);
}

// Every address has its own function; it runs when the browser asks for that address.
void handleRoot() {
  sendPage();
}

// The script asks for this address. The answer is a short text, the page stays where it is.
void handleValue() {
  String text = valueText();
  server.sendHeader("Cache-Control", "no-store");
  server.send(200, "text/plain", text);
}

void handleNotFound() {
  server.send(404, "text/plain; charset=utf-8", TEXT_NOT_FOUND);
}

// Watches the connection: prints the IP address once connected and reports a drop. The ESP8266
// rejoins a lost network by itself.
void checkWifi() {
  bool up = WiFi.status() == WL_CONNECTED;
  if (up && !wifiUp) {
    hintDone = true;
    Serial.println("Wi-Fi connected");
    Serial.print("Open in your browser: ");
    Serial.print("http://");
    Serial.println(WiFi.localIP());
  } else if (!up && wifiUp) {
    Serial.println("Wi-Fi lost. Reconnecting");
  }
  wifiUp = up;

  if (!up && !hintDone && millis() > WIFI_HINT_MS) {
    hintDone = true;
    Serial.println("Could not join the Wi-Fi");
    Serial.println("Check the network name and password");
    Serial.println("The ESP8266 only sees 2.4 GHz networks");
  }
}

void setup() {
  Serial.begin(115200);
  Serial.println();
  Serial.println("Waterproof thermometer");
  Wire.begin(PIN_SDA, PIN_SCL);
  display.begin(SSD1306_SWITCHCAPVCC, OLED_ADDRESS);
  display.setTextColor(SSD1306_WHITE);
  // The library must not wait until the reading is done; loop stays free and the page never stalls.
  probe.begin();
  probe.setResolution(12);
  probe.setWaitForConversion(false);
  if (probe.getDeviceCount() == 0) {
    Serial.println("Sensor not found. Check the 4.7 kOhm resistor");
  }
  probe.requestTemperatures();
  lastRequest = millis();
  if (strncmp(WIFI_SSID, "YOUR_", 5) == 0) {
    Serial.println("Put your Wi-Fi name and password in the code");
  }
  Serial.println("Connecting to Wi-Fi");
  // The board opens no network of its own, it joins yours
  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);

  server.on("/", handleRoot);
  server.on("/value", handleValue);
  server.onNotFound(handleNotFound);
  server.begin();
}

// loop never waits: a long delay would freeze the page and can drop the Wi-Fi.
void loop() {
  checkWifi();
  readSensor();
  server.handleClient();                  // Handles a waiting request
}
