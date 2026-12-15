// ─────────────────────────────────────────
//   BlueGrays · bluegrays.com
//   ESP8266 Web Doorbell: Tap the Bell on Your Phone and the NodeMCU Plays Ding Dong
// ─────────────────────────────────────────
// The NodeMCU joins your home Wi-Fi and serves a doorbell page. Open the
// board's IP address in the browser of a phone on the same network and tap
// the bell: the buzzer plays ding dong twice. The melody is timed with
// millis, not delay, so the board keeps answering the page while it plays.
//
// Pins:
//   D5 (GPIO14) -> passive buzzer plus (+) leg
//   GND         -> passive buzzer other leg

#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>

// ============ WI-FI NETWORK ============
// Write the name and password of your own network inside the quotes. The ESP8266 only joins 2.4 GHz
// networks.
const char *const WIFI_SSID = "YOUR_WIFI_NAME";
const char *const WIFI_PASSWORD = "YOUR_WIFI_PASSWORD";
const unsigned long WIFI_HINT_MS = 20000; // Time until the hint (ms)

// ============ PINS ============
// D3, D4 and D8 have a special job while the board starts; the buzzer uses the spare pin D5.
const uint8_t PIN_BUZZER = D5;            // GPIO14

// ============ MELODY ============
// The frequency (Hz) and the length (ms) of every note. 0 Hz is a rest. tone needs a passive
// buzzer; an active one only makes a single sound.
const unsigned int NOTE_HZ[] = {659, 523, 0, 659, 523};
const unsigned long NOTE_MS[] = {300, 500, 200, 300, 500};
const uint8_t NOTE_COUNT = 5;

// ============ PAGE TEXTS ============
const char TEXT_TITLE[] = "Doorbell";
const char TEXT_RING[] = "RING";
const char TEXT_NOT_FOUND[] = "Page not found";

// ============ WEB PAGE ============
// The fixed top of the page: UTF-8 encoding, a phone-friendly width and the looks (CSS).
const char PAGE_HEAD[] = R"rawliteral(<!DOCTYPE html><html><head><meta charset="utf-8">
<meta name="viewport" content="width=device-width,initial-scale=1"><title>ESP8266</title>
<style>
body{margin:0;padding:28px 20px;background:#0f172a;color:#f8fafc;font-family:sans-serif;
text-align:center}
h1{font-size:26px;margin:0 0 28px}
a{display:block;width:240px;height:240px;margin:0 auto;border-radius:50%;background:#334155;
color:#f8fafc;font-size:28px;font-weight:bold;line-height:240px;text-decoration:none}
a.on{background:#facc15;color:#0f172a}
p{font-size:56px;font-weight:bold;margin:24px 0 0;color:#38bdf8}
</style></head><body>)rawliteral";

ESP8266WebServer server(80);              // Port 80: the web default
bool ringing = false;
uint8_t noteIndex = 0;
unsigned long noteStart = 0;
unsigned int ringCount = 0;
bool wifiUp = false;
bool hintDone = false;

// Starts the current note: tone keeps switching the pin at that frequency until it is told
// otherwise. A rest turns the sound off.
void startNote() {
  if (NOTE_HZ[noteIndex] > 0) {
    tone(PIN_BUZZER, NOTE_HZ[noteIndex]);
  } else {
    noTone(PIN_BUZZER);
  }
  noteStart = millis();
}

// Builds the page and sends it to the browser: the bell button and how many times it has rung.
void sendPage() {
  String html = PAGE_HEAD;
  html += "<h1>";
  html += TEXT_TITLE;
  html += ringing ? "</h1><a class=\"on\" href=\"/ring\">" : "</h1><a href=\"/ring\">";
  html += TEXT_RING;
  html += "</a><p>";
  html += ringCount;
  html += "</p></body></html>";
  // The browser must not keep a copy of the page; every tap has to reach the board.
  server.sendHeader("Cache-Control", "no-store");
  // While the bell rings the browser reloads the page two seconds later; the button goes back to
  // normal.
  if (ringing) {
    server.sendHeader("Refresh", "2");
  }
  server.send(200, "text/html; charset=utf-8", html);
}

// An address that has done its job sends the browser back to the root page (303). The address bar
// always shows / and reloading the page does not repeat the last tap.
void goHome() {
  server.sendHeader("Location", "/");
  server.send(303);
}

// Every address has its own function; it runs when the browser asks for that address.
void handleRoot() {
  sendPage();
}

// The bell button: starts the melody at the first note. A tap while it is playing changes nothing.
void handleRing() {
  if (!ringing) {
    ringing = true;
    noteIndex = 0;
    ringCount++;
    startNote();
    Serial.print("Doorbell rang: ");
    Serial.println(ringCount);
  }
  goHome();
}

void handleNotFound() {
  server.send(404, "text/plain; charset=utf-8", TEXT_NOT_FOUND);
}

// The clock of the melody: moves on to the next note once the current one has had its time and goes
// silent after the last one. It never waits, it only looks at the time that has passed, so loop
// keeps turning and the page keeps working.
void runMelody() {
  if (!ringing || millis() - noteStart < NOTE_MS[noteIndex]) {
    return;
  }
  noteIndex++;
  if (noteIndex >= NOTE_COUNT) {
    ringing = false;
    noTone(PIN_BUZZER);
    return;
  }
  startNote();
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
  pinMode(PIN_BUZZER, OUTPUT);
  digitalWrite(PIN_BUZZER, LOW);
  Serial.println();
  Serial.println("Web doorbell");
  if (strncmp(WIFI_SSID, "YOUR_", 5) == 0) {
    Serial.println("Put your Wi-Fi name and password in the code");
  }
  Serial.println("Connecting to Wi-Fi");
  // The board opens no network of its own, it joins yours
  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);

  server.on("/", handleRoot);
  server.on("/ring", handleRing);
  server.onNotFound(handleNotFound);
  server.begin();
}

// loop never waits: a long delay would freeze the page and can drop the Wi-Fi.
void loop() {
  checkWifi();
  runMelody();
  server.handleClient();                  // Handles a waiting request
}
