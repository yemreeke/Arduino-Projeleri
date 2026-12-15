// ─────────────────────────────────────────
//   BlueGrays · bluegrays.com
//   ESP8266 Pressure and Altitude Meter: Air Pressure and Height with a BMP280 on an OLED and Your Phone
// ─────────────────────────────────────────
// The NodeMCU measures the air pressure and the temperature with a BMP280
// sensor and works out your height (altitude) from the pressure. The
// values show up on a 0.96 inch OLED screen, and the same data is
// refreshed every two seconds on a web page in your home Wi-Fi.
//
// Pins:
//   D1 (GPIO5)  -> OLED SCL, BMP280 SCL
//   D2 (GPIO4)  -> OLED SDA, BMP280 SDA
//   3V3         -> OLED VCC, BMP280 VCC
//   GND         -> OLED GND, BMP280 GND

#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <Adafruit_BMP280.h>

// ============ WI-FI NETWORK ============
// Write the name and password of your own network inside the quotes. The ESP8266 only joins 2.4 GHz
// networks.
const char *const WIFI_SSID = "YOUR_WIFI_NAME";
const char *const WIFI_PASSWORD = "YOUR_WIFI_PASSWORD";
const unsigned long WIFI_HINT_MS = 20000; // Time until the hint (ms)

// ============ PINS ============
// The OLED and the BMP280 share the same I2C bus: both SDA pins go to D2 and both SCL pins to D1.
// Every device has its own address, so they do not get mixed up.
const uint8_t PIN_SDA = D2;               // GPIO4
const uint8_t PIN_SCL = D1;               // GPIO5
const uint8_t OLED_ADDRESS = 0x3C;
// Most BMP280 boards answer at 0x76; try 0x77 if the sensor is not found.
const uint8_t BMP_ADDRESS = 0x76;
const int SCREEN_WIDTH = 128;             // pixels
const int SCREEN_HEIGHT = 64;             // pixels

// ============ MEASUREMENT ============
// The air pressure at sea level (hPa). The altitude is worked out against this number; with today's
// value from a weather report the altitude is right within a few metres.
const float SEA_LEVEL_HPA = 1013.25;
const unsigned long READ_MS = 2000;       // ms

// ============ PAGE TEXTS ============
const char TEXT_TITLE[] = "Pressure and Altitude";
const char TEXT_NOT_FOUND[] = "Page not found";

// ============ WEB PAGE ============
// The fixed top of the page: UTF-8 encoding, a phone-friendly width and the looks (CSS).
const char PAGE_HEAD[] = R"rawliteral(<!DOCTYPE html><html><head><meta charset="utf-8">
<meta name="viewport" content="width=device-width,initial-scale=1"><title>ESP8266</title>
<style>
body{margin:0;padding:28px 20px;background:#0f172a;color:#f8fafc;font-family:sans-serif;
text-align:center}
h1{font-size:24px;margin:0 0 24px}
p{font-size:56px;font-weight:bold;margin:0 0 16px;color:#38bdf8}
p.a{color:#34d399}
p.t{font-size:40px;color:#fb923c}
</style></head><body>)rawliteral";

// The script of the page: every two seconds it asks the board for /value and gets a short text like
// 1008.4 43 21.5: the pressure, the altitude and the temperature. When the sensor cannot be read
// the answer is a dash.
const char PAGE_SCRIPT[] = R"rawliteral(<script>
setInterval(function(){
fetch('/value').then(function(r){return r.text()}).then(function(t){
var p=t.split(' ');
document.getElementById('p').textContent=p[0];
document.getElementById('a').textContent=p[1]||'-';
document.getElementById('t').textContent=p[2]||'-';
})},2000);
</script></body></html>)rawliteral";

ESP8266WebServer server(80);              // Port 80: the web default
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);
Adafruit_BMP280 bmp;
float pressure = 0;                       // hPa
float altitude = 0;                       // m
float temperature = 0;                    // C
bool sensorOk = false;
unsigned long lastRead = 0;
bool wifiUp = false;
bool hintDone = false;

// Draws the whole screen: the temperature on top, the big pressure (hPa) in the middle and the
// altitude with a mountain icon below. A question mark replaces the pressure when the sensor cannot
// be read.
void drawScreen() {
  display.clearDisplay();
  display.setTextSize(1);
  display.setCursor(0, 0);
  display.print("BMP280");
  if (sensorOk) {
    display.setCursor(86, 0);
    display.print(temperature, 1);
    display.write(247);
    display.print("C");
  }
  display.setTextSize(3);
  display.setCursor(0, 16);
  if (sensorOk) {
    display.print(lround(pressure));
  } else {
    display.print("?");
  }
  display.setTextSize(1);
  display.setCursor(110, 30);
  display.print("hPa");
  display.fillTriangle(0, 63, 8, 47, 16, 63, SSD1306_WHITE);
  display.setTextSize(2);
  display.setCursor(24, 48);
  if (sensorOk) {
    display.print(lround(altitude));
    display.print(" m");
  }
  display.display();
}

// Reads the sensor every two seconds. readPressure gives Pascal; divided by 100 it becomes hPa. The
// altitude comes from how far the pressure has dropped compared with sea level.
void readSensor() {
  if (millis() - lastRead < READ_MS) {
    return;
  }
  lastRead = millis();
  float p = bmp.readPressure();
  if (isnan(p)) {
    if (sensorOk) {
      Serial.println("Sensor read failed");
    }
    sensorOk = false;
    drawScreen();
    return;
  }
  sensorOk = true;
  pressure = p / 100;
  altitude = bmp.readAltitude(SEA_LEVEL_HPA);
  temperature = bmp.readTemperature();
  Serial.print("Pressure: ");
  Serial.print(pressure, 1);
  Serial.print(" hPa  ");
  Serial.print(altitude, 0);
  Serial.print(" m  ");
  Serial.print(temperature, 1);
  Serial.println(" C");
  drawScreen();
}

// Joins the three values into one text: 1008.4 43 21.5. A dash when the sensor cannot be read.
String valueText() {
  if (!sensorOk) {
    return "-";
  }
  String text = String(pressure, 1);
  text += " ";
  text += lround(altitude);
  text += " ";
  text += String(temperature, 1);
  return text;
}

// Builds the page with the current values and sends it to the browser; the script keeps it up to
// date after that.
void sendPage() {
  String html = PAGE_HEAD;
  html += "<h1>";
  html += TEXT_TITLE;
  html += "</h1><p><span id=\"p\">";
  html += sensorOk ? String(pressure, 1) : String("-");
  html += "</span> hPa</p><p class=\"a\"><span id=\"a\">";
  html += sensorOk ? String(lround(altitude)) : String("-");
  html += "</span> m</p><p class=\"t\"><span id=\"t\">";
  html += sensorOk ? String(temperature, 1) : String("-");
  html += "</span> &deg;C</p>";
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
  Serial.println("Pressure and altitude");
  Wire.begin(PIN_SDA, PIN_SCL);
  display.begin(SSD1306_SWITCHCAPVCC, OLED_ADDRESS);
  display.setTextColor(SSD1306_WHITE);
  // Starts the sensor at its address; begin returns false when there is no answer. In normal mode
  // the sensor measures by itself, and the filter smooths short ripples.
  if (bmp.begin(BMP_ADDRESS)) {
    bmp.setSampling(Adafruit_BMP280::MODE_NORMAL, Adafruit_BMP280::SAMPLING_X2,
                    Adafruit_BMP280::SAMPLING_X16, Adafruit_BMP280::FILTER_X16,
                    Adafruit_BMP280::STANDBY_MS_500);
  } else {
    Serial.println("Sensor not found. Try the address 0x77");
  }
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
