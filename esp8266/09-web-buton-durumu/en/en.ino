// ─────────────────────────────────────────
//   BlueGrays · bluegrays.com
//   ESP8266 Button State on a Web Page: Press the Button on the NodeMCU and Your Phone Shows It at Once
// ─────────────────────────────────────────
// The NodeMCU joins your home Wi-Fi and shows the state of a push button
// on a web page. Open the board's IP address in the browser of a phone on
// the same network: press the button on the breadboard and the page says
// pressed and counts the press. The page asks the board for the state
// three times a second, so it follows the button by itself.
//
// Pins:
//   D5 (GPIO14) -> one leg of the button
//   GND         -> the other leg of the button (other column)

#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>

// ============ WI-FI NETWORK ============
// Write the name and password of your own network inside the quotes. The ESP8266 only joins 2.4 GHz
// networks.
const char *const WIFI_SSID = "YOUR_WIFI_NAME";
const char *const WIFI_PASSWORD = "YOUR_WIFI_PASSWORD";
const unsigned long WIFI_HINT_MS = 20000; // Time until the hint (ms)

// ============ PINS ============
// D3, D4 and D8 have a special job while the board starts; a button there can keep the board from
// booting. The button uses the spare pin D5.
const uint8_t PIN_BUTTON = D5;            // GPIO14
const unsigned long DEBOUNCE_MS = 30;     // ms

// ============ PAGE TEXTS ============
const char TEXT_TITLE[] = "Button State";
const char TEXT_PRESSED[] = "PRESSED";
const char TEXT_RELEASED[] = "RELEASED";
const char TEXT_NOT_FOUND[] = "Page not found";

// ============ WEB PAGE ============
// The fixed top of the page: UTF-8 encoding, a phone-friendly width and the looks (CSS).
const char PAGE_HEAD[] = R"rawliteral(<!DOCTYPE html><html><head><meta charset="utf-8">
<meta name="viewport" content="width=device-width,initial-scale=1"><title>ESP8266</title>
<style>
body{margin:0;padding:28px 20px;background:#0f172a;color:#f8fafc;font-family:sans-serif;
text-align:center}
h1{font-size:26px;margin:0 0 28px}
p{max-width:300px;margin:0 auto;padding:44px 0;border-radius:24px;font-size:30px;font-weight:bold;
background:#334155}
p.a{display:none;background:#22c55e;color:#0f172a}
.on p.a{display:block}
.on p.b{display:none}
div{font-size:72px;font-weight:bold;margin:28px 0 0;color:#38bdf8}
</style></head>)rawliteral";

// The script of the page: three times a second it asks the board for /state and gets a short text
// like 1 7: pressed or not, then the press count. It switches the look of the page and writes the
// count.
const char PAGE_SCRIPT[] = R"rawliteral(<script>
setInterval(function(){
fetch('/state').then(function(r){return r.text()}).then(function(t){
document.body.className=t.charAt(0)=='1'?'on':'';
document.getElementById('n').textContent=t.substring(2);
})},300);
</script></body></html>)rawliteral";

ESP8266WebServer server(80);              // Port 80: the web default
bool pressed = false;
bool lastReading = false;
unsigned long lastChange = 0;
unsigned int pressCount = 0;
bool wifiUp = false;
bool hintDone = false;

// Reads the button without waiting. INPUT_PULLUP keeps the pin HIGH; a press connects it to GND, so
// LOW means pressed. A change only counts once the pin has stayed the same for DEBOUNCE_MS.
void readButton() {
  bool reading = digitalRead(PIN_BUTTON) == LOW;
  if (reading != lastReading) {
    lastReading = reading;
    lastChange = millis();
  }
  if (reading == pressed || millis() - lastChange < DEBOUNCE_MS) {
    return;
  }
  pressed = reading;
  if (pressed) {
    pressCount++;
    Serial.print("Button pressed: ");
    Serial.println(pressCount);
  } else {
    Serial.println("Button released");
  }
}

// Builds the page for the current state and sends it to the browser. Both words are in the page;
// the looks (CSS) pick the one that shows.
void sendPage() {
  String html = PAGE_HEAD;
  html += pressed ? "<body class=\"on\"><h1>" : "<body><h1>";
  html += TEXT_TITLE;
  html += "</h1><p class=\"a\">";
  html += TEXT_PRESSED;
  html += "</p><p class=\"b\">";
  html += TEXT_RELEASED;
  html += "</p><div id=\"n\">";
  html += pressCount;
  html += "</div>";
  html += PAGE_SCRIPT;
  // The browser must not keep a copy of the page; every tap has to reach the board.
  server.sendHeader("Cache-Control", "no-store");
  server.send(200, "text/html; charset=utf-8", html);
}

// Every address has its own function; it runs when the browser asks for that address.
void handleRoot() {
  sendPage();
}

// The script asks for this address. The answer is a short text: 1 or 0, a space and the press
// count.
void handleState() {
  String text = pressed ? "1 " : "0 ";
  text += pressCount;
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
  pinMode(PIN_BUTTON, INPUT_PULLUP);
  Serial.println();
  Serial.println("Web button state");
  if (strncmp(WIFI_SSID, "YOUR_", 5) == 0) {
    Serial.println("Put your Wi-Fi name and password in the code");
  }
  Serial.println("Connecting to Wi-Fi");
  // The board opens no network of its own, it joins yours
  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);

  server.on("/", handleRoot);
  server.on("/state", handleState);
  server.onNotFound(handleNotFound);
  server.begin();
}

// loop never waits: a long delay would freeze the page and can drop the Wi-Fi.
void loop() {
  checkWifi();
  readButton();
  server.handleClient();                  // Handles a waiting request
}
