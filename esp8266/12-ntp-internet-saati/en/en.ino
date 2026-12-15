// ─────────────────────────────────────────
//   BlueGrays · bluegrays.com
//   ESP8266 NTP Internet Clock: Let the NodeMCU Learn the Time Online, No Battery or Module
// ─────────────────────────────────────────
// The NodeMCU joins your home Wi-Fi, learns the time from an NTP server on
// the internet and prints it to the Serial port once a second. No battery
// or clock module is needed; the board keeps counting by itself and
// corrects the time from the server now and then.
//
// Pins:
//   Micro USB   -> computer (power + Serial port)

#include <ESP8266WiFi.h>
#include <time.h>

// ============ WI-FI NETWORK ============
// Write the name and password of your own network inside the quotes. The ESP8266 only joins 2.4 GHz
// networks.
const char *const WIFI_SSID = "YOUR_WIFI_NAME";
const char *const WIFI_PASSWORD = "YOUR_WIFI_PASSWORD";
const unsigned long WIFI_HINT_MS = 20000; // Time until the hint (ms)

// ============ CLOCK ============
// The time zone in seconds: Turkiye is UTC+3 with no daylight saving. Change the 3 for another
// country.
const long UTC_OFFSET_S = 3 * 3600;
const char *const NTP_SERVER = "pool.ntp.org";
const unsigned long PRINT_MS = 1000;      // ms
// Until the board learns the time, time returns a small number; past this date (2020) the clock is
// set.
const time_t CLOCK_SET_AFTER = 1600000000;

bool clockSet = false;
unsigned long lastPrint = 0;
bool wifiUp = false;
bool hintDone = false;

// Prints the time once a second. It does not wait: it looks at the time passed since the last
// print.
void showTime() {
  if (millis() - lastPrint < PRINT_MS) {
    return;
  }
  lastPrint = millis();
  time_t now = time(nullptr);
  if (now < CLOCK_SET_AFTER) {
    return;
  }
  struct tm *t = localtime(&now);
  char text[12];
  if (!clockSet) {
    clockSet = true;
    strftime(text, sizeof(text), "%d.%m.%Y", t);
    Serial.println("Time received");
    Serial.print("Date: ");
    Serial.println(text);
  }
  strftime(text, sizeof(text), "%H:%M:%S", t);
  Serial.print("Time: ");
  Serial.println(text);
}

// Watches the connection: reports when it is made and when it drops. The ESP8266 rejoins a lost
// network by itself.
void checkWifi() {
  bool up = WiFi.status() == WL_CONNECTED;
  if (up && !wifiUp) {
    hintDone = true;
    Serial.println("Wi-Fi connected");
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
  Serial.println("NTP internet clock");
  if (strncmp(WIFI_SSID, "YOUR_", 5) == 0) {
    Serial.println("Put your Wi-Fi name and password in the code");
  }
  Serial.println("Connecting to Wi-Fi");
  // The board opens no network of its own, it joins yours
  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  // Tells the board the time zone and the server. Once on Wi-Fi the board asks for the time by
  // itself and refreshes it now and then.
  configTime(UTC_OFFSET_S, 0, NTP_SERVER);
}

// loop never waits: a long delay would freeze the page and can drop the Wi-Fi.
void loop() {
  checkWifi();
  showTime();
}
