// ─────────────────────────────────────────
//   BlueGrays · bluegrays.com
//   ESP8266 Router-Free LED Control: the NodeMCU Opens Its Own Wi-Fi Network (Access Point)
// ─────────────────────────────────────────
// The NodeMCU opens its own Wi-Fi network (an access point); no router or
// internet needed. Join it with your phone, open 192.168.4.1 in the
// browser and you can switch the LED on and off and set its brightness in
// three steps. The page also shows how many devices are joined.
//
// Pins:
//   D1 (GPIO5) -> 220 ohm resistor -> LED anode (long leg)
//   GND        -> LED cathode (short leg)

#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>

// ============ ACCESS POINT ============
// The name and password of the network the board opens. The password is an EXAMPLE: write your own,
// at least 8 characters.
const char *const AP_SSID = "BlueGrays-LED";
const char *const AP_PASSWORD = "12345678";

// ============ PINS ============
// D3, D4 and D8 have a special job while the board starts; the LED uses a spare pin such as D1.
const uint8_t PIN_LED = D1;               // GPIO5

// ============ BRIGHTNESS ============
// analogWrite values: 0 is off, 255 is full. The eye tells dim light apart more easily, so the low
// and medium steps are small numbers.
const uint8_t LEVEL_LOW = 25;
const uint8_t LEVEL_MID = 100;
const uint8_t LEVEL_FULL = 255;

// ============ PAGE TEXTS ============
const char TEXT_TITLE[] = "Router-Free LED";
const char TEXT_LED_ON[] = "LED is on";
const char TEXT_LED_OFF[] = "LED is off";
const char TEXT_TURN_ON[] = "TURN ON";
const char TEXT_TURN_OFF[] = "TURN OFF";
const char TEXT_BRIGHTNESS[] = "Brightness";
const char TEXT_LOW[] = "Low";
const char TEXT_MID[] = "Medium";
const char TEXT_FULL[] = "Full";
const char TEXT_DEVICES[] = "Connected devices";
const char TEXT_NOT_FOUND[] = "Page not found";

// ============ WEB PAGE ============
// The fixed top of the page: UTF-8 encoding, a phone-friendly width, a reload every 5 seconds and
// the looks (CSS).
const char PAGE_HEAD[] = R"rawliteral(<!DOCTYPE html><html><head><meta charset="utf-8">
<meta name="viewport" content="width=device-width,initial-scale=1">
<meta http-equiv="refresh" content="5;url=/"><title>ESP8266 LED</title>
<style>
body{margin:0;padding:32px 20px;background:#0f172a;color:#f8fafc;font-family:sans-serif;
text-align:center}
h1{font-size:26px;margin:0 0 8px}
p{font-size:20px;color:#94a3b8;margin:0 0 24px}
a{display:block;max-width:300px;margin:0 auto 32px;padding:40px 0;border-radius:28px;
background:#334155;color:#f8fafc;font-size:32px;font-weight:bold;text-decoration:none}
a.on{background:#facc15;color:#1f2937}
div{display:flex;max-width:308px;margin:0 auto 32px}
div a{flex:1;margin:0 4px;padding:18px 0;border-radius:16px;font-size:17px}
</style></head><body>)rawliteral";

ESP8266WebServer server(80);              // Port 80: the web default
bool ledOn = false;
uint8_t level = LEVEL_FULL;               // The chosen brightness
uint8_t deviceCount = 0;                  // Devices joined to the board

// Lights the LED at the chosen brightness or turns it off and reports it on the Serial port.
// analogWrite switches the pin on and off very fast (PWM): the bigger the number, the brighter the
// LED.
void setLed(bool on) {
  ledOn = on;
  analogWrite(PIN_LED, on ? level : 0);
  if (on) {
    Serial.print("LED on, brightness: ");
    Serial.println(level);
  } else {
    Serial.println("LED off");
  }
}

// Adds one brightness button to the page; the chosen step is yellow while the LED is on.
void addLevelButton(String &html, const char *address, const char *text, uint8_t value) {
  html += (ledOn && level == value) ? "<a class=\"on\" href=\"" : "<a href=\"";
  html += address;
  html += "\">";
  html += text;
  html += "</a>";
}

// Builds the page for the current state and sends it to the browser: the on and off button, three
// brightness buttons and the number of devices joined to the board.
void sendPage() {
  String html = PAGE_HEAD;
  html += "<h1>";
  html += TEXT_TITLE;
  html += "</h1><p>";
  html += ledOn ? TEXT_LED_ON : TEXT_LED_OFF;
  html += "</p>";
  html += ledOn ? "<a class=\"on\" href=\"/off\">" : "<a href=\"/on\">";
  html += ledOn ? TEXT_TURN_OFF : TEXT_TURN_ON;
  html += "</a><p>";
  html += TEXT_BRIGHTNESS;
  html += "</p><div>";
  addLevelButton(html, "/low", TEXT_LOW, LEVEL_LOW);
  addLevelButton(html, "/mid", TEXT_MID, LEVEL_MID);
  addLevelButton(html, "/full", TEXT_FULL, LEVEL_FULL);
  html += "</div><p>";
  html += TEXT_DEVICES;
  html += ": ";
  html += deviceCount;
  html += "</p></body></html>";
  // The browser must not keep a copy of the page; every tap has to reach the board.
  server.sendHeader("Cache-Control", "no-store");
  server.send(200, "text/html; charset=utf-8", html);
}

// Every address has its own function; it runs when the browser asks for that address.
void handleRoot() {
  sendPage();
}

void handleOn() {
  setLed(true);
  sendPage();
}

void handleOff() {
  setLed(false);
  sendPage();
}

// Picking a brightness also turns the LED on.
void setLevel(uint8_t value) {
  level = value;
  setLed(true);
  sendPage();
}

void handleLow() {
  setLevel(LEVEL_LOW);
}

void handleMid() {
  setLevel(LEVEL_MID);
}

void handleFull() {
  setLevel(LEVEL_FULL);
}

void handleNotFound() {
  server.send(404, "text/plain; charset=utf-8", TEXT_NOT_FOUND);
}

// Prints the new count on the Serial port when a device joins or leaves the network.
void checkDevices() {
  uint8_t count = WiFi.softAPgetStationNum();
  if (count != deviceCount) {
    deviceCount = count;
    Serial.print("Connected devices: ");
    Serial.println(deviceCount);
  }
}

void setup() {
  Serial.begin(115200);
  pinMode(PIN_LED, OUTPUT);
  digitalWrite(PIN_LED, LOW);             // Start with the LED off
  analogWriteRange(255);                  // Brightness range 0-255
  Serial.println();
  Serial.println("Router-free LED control");
  if (strcmp(AP_PASSWORD, "12345678") == 0) {
    Serial.println("Example password in use, change it");
  }
  // The board opens its own network, no router needed. softAP returns false if the password is
  // shorter than 8 characters.
  WiFi.mode(WIFI_AP);
  if (WiFi.softAP(AP_SSID, AP_PASSWORD)) {
    Serial.print("Network is up, join it with your phone: ");
    Serial.println(AP_SSID);
    Serial.print("Open in your browser: ");
    Serial.print("http://");
    Serial.println(WiFi.softAPIP());
  } else {
    Serial.println("Could not start the network");
    Serial.println("The password needs at least 8 characters");
  }

  server.on("/", handleRoot);
  server.on("/on", handleOn);
  server.on("/off", handleOff);
  server.on("/low", handleLow);
  server.on("/mid", handleMid);
  server.on("/full", handleFull);
  server.onNotFound(handleNotFound);
  server.begin();
}

// loop never waits: a long delay would freeze the page and can drop the Wi-Fi.
void loop() {
  checkDevices();
  server.handleClient();                  // Handles a waiting request
}
