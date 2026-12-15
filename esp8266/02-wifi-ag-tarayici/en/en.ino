// ─────────────────────────────────────────
//   BlueGrays · bluegrays.com
//   ESP8266 Wi-Fi Network Scanner: List Nearby Networks by Signal Strength with a NodeMCU
// ─────────────────────────────────────────
// The NodeMCU scans the Wi-Fi networks around it, sorts them by signal
// strength and lists them in the Serial Monitor (115200): bar chart,
// percent, dBm, channel, name, secured or open. The onboard LED blinks
// fast or slow to match the strongest network. The scan repeats every 10
// seconds. No extra parts are needed. The ESP8266 only sees 2.4 GHz
// networks.
//
// Pins:
//   D4 (GPIO2) -> Onboard blue LED

#include <ESP8266WiFi.h>

// The onboard LED is inverted: writing LOW turns it on, HIGH turns it off.
const uint8_t PIN_LED = LED_BUILTIN;         // GPIO2, labelled D4 on board
const uint8_t LED_ON = LOW;
const uint8_t LED_OFF = HIGH;

// ============ SETTINGS ============
const unsigned long SCAN_PERIOD_MS = 10000;  // Time between two scans (ms)
const int MAX_NETWORKS = 50;                 // Most networks to list
const int BAR_LENGTH = 10;                   // Length of the bar chart
const unsigned long BLINK_FAST_MS = 100;     // LED interval at 100%
const unsigned long BLINK_SLOW_MS = 1000;    // LED interval at 0%

int order[MAX_NETWORKS];                     // Network numbers, sorted

// Turns a dBm value into a signal percentage from 0 to 100: -100 dBm or less is 0, -50 dBm or more
// is 100.
int signalPercent(int rssi) {
  return constrain(2 * (rssi + 100), 0, 100);
}

// Prints the percentage as a bar chart: hash signs for the filled part, dots for the rest.
void printBar(int percent) {
  int filled = percent * BAR_LENGTH / 100;
  for (int i = 0; i < BAR_LENGTH; i++) {
    Serial.print(i < filled ? '#' : '.');
  }
}

// Arranges the network numbers by signal strength: the strongest network goes to the front of the
// order array.
void sortBySignal(int count) {
  for (int i = 0; i < count; i++) {
    order[i] = i;
  }
  for (int i = 1; i < count; i++) {
    int current = order[i];
    int j = i - 1;
    while (j >= 0 && WiFi.RSSI(order[j]) < WiFi.RSSI(current)) {
      order[j + 1] = order[j];               // Move the weaker one down
      j--;
    }
    order[j + 1] = current;
  }
}

// Prints one network on a single line: rank, bar, percent, dBm, channel, name and security.
void printNetwork(int rank, int index) {
  int rssi = WiFi.RSSI(index);
  int channel = WiFi.channel(index);
  bool isOpen = WiFi.encryptionType(index) == ENC_TYPE_NONE;
  String name = WiFi.SSID(index);
  if (name.length() == 0) {
    name = "hidden network";      // A network hiding its name
  }

  Serial.printf("%2d  ", rank);
  printBar(signalPercent(rssi));
  Serial.printf("  %3d%%  %4d dBm  CH %2d  ", signalPercent(rssi), rssi, channel);
  Serial.print(name);
  Serial.print("  [");
  Serial.print(isOpen ? "open" : "secured");
  Serial.println("]");
}

// Waits until the next scan. Unless blinkMs is 0, the LED blinks at that interval.
void waitForNextScan(unsigned long scanStart, unsigned long blinkMs) {
  bool ledOn = false;
  while (millis() - scanStart < SCAN_PERIOD_MS) {
    unsigned long left = SCAN_PERIOD_MS - (millis() - scanStart);
    if (blinkMs == 0) {
      delay(left);                           // No network: LED stays off
    } else {
      delay(min(blinkMs, left));
      ledOn = !ledOn;
      digitalWrite(PIN_LED, ledOn ? LED_ON : LED_OFF);
    }
  }
  digitalWrite(PIN_LED, LED_OFF);
}

void setup() {
  Serial.begin(115200);
  pinMode(PIN_LED, OUTPUT);
  digitalWrite(PIN_LED, LED_OFF);            // Start with the LED off
  WiFi.mode(WIFI_STA);                       // Station mode only
  WiFi.disconnect();                         // Do not join any network
  delay(100);
  Serial.println();
  Serial.println("ESP8266 Wi-Fi scanner is ready");
}

void loop() {
  unsigned long scanStart = millis();
  unsigned long blinkMs = 0;

  Serial.println();
  Serial.println("Scanning...");
  digitalWrite(PIN_LED, LED_ON);             // LED is on during the scan
  int count = WiFi.scanNetworks(false, true);     // true: hidden ones too
  digitalWrite(PIN_LED, LED_OFF);

  if (count <= 0) {
    Serial.println("No networks found");
  } else {
    if (count > MAX_NETWORKS) {
      count = MAX_NETWORKS;
    }
    sortBySignal(count);
    Serial.print("Networks found: ");
    Serial.println(count);
    for (int i = 0; i < count; i++) {
      printNetwork(i + 1, order[i]);
    }

    // The strongest network is at the top of the list. The stronger it is, the faster the LED
    // blinks.
    int best = signalPercent(WiFi.RSSI(order[0]));
    blinkMs = BLINK_SLOW_MS - best * (BLINK_SLOW_MS - BLINK_FAST_MS) / 100;
    Serial.print("LED interval (ms): ");
    Serial.println(blinkMs);
  }
  WiFi.scanDelete();                         // Free the scan results

  waitForNextScan(scanStart, blinkMs);
}
