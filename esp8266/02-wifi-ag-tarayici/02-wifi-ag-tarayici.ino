// ─────────────────────────────────────────
//   BlueGrays · bluegrays.com
//   ESP8266 Wi-Fi Ağ Tarayıcı: NodeMCU ile Çevredeki Ağları Sinyal Gücüne Göre Listele
// ─────────────────────────────────────────
// NodeMCU çevredeki Wi-Fi ağlarını tarar, sinyal gücüne göre sıralar ve
// Seri Port Ekranı'nda (115200) listeler: çubuk grafik, yüzde, dBm, kanal,
// ağ adı, şifreli mi açık mı. Kart üstü LED en güçlü ağın sinyaline göre
// hızlı ya da yavaş yanıp söner. Tarama 10 saniyede bir yenilenir. Ek
// parça gerekmez. ESP8266 yalnız 2.4 GHz ağları görür.
//
// Pinler:
//   D4 (GPIO2) -> Kart üstü mavi LED

#include <ESP8266WiFi.h>

// Kart üstü LED ters çalışır: pine LOW yazınca yanar, HIGH yazınca söner.
const uint8_t PIN_LED = LED_BUILTIN;         // GPIO2, kartta D4 yazar
const uint8_t LED_ON = LOW;
const uint8_t LED_OFF = HIGH;

// ============ AYARLAR ============
const unsigned long SCAN_PERIOD_MS = 10000;  // İki tarama arası (ms)
const int MAX_NETWORKS = 50;                 // Listelenecek en çok ağ
const int BAR_LENGTH = 10;                   // Çubuk grafiğin uzunluğu
const unsigned long BLINK_FAST_MS = 100;     // %100 sinyalde LED aralığı
const unsigned long BLINK_SLOW_MS = 1000;    // %0 sinyalde LED aralığı

int order[MAX_NETWORKS];                     // Sıralı ağ numaraları

// dBm değerini 0-100 arası sinyal yüzdesine çevirir: -100 dBm ve altı 0, -50 dBm ve üstü 100.
int signalPercent(int rssi) {
  return constrain(2 * (rssi + 100), 0, 100);
}

// Yüzdeyi çubuk grafik olarak yazar: dolu kısım kare işareti, boş kısım nokta.
void printBar(int percent) {
  int filled = percent * BAR_LENGTH / 100;
  for (int i = 0; i < BAR_LENGTH; i++) {
    Serial.print(i < filled ? '#' : '.');
  }
}

// Ağ numaralarını sinyal gücüne göre dizer: en güçlü ağ order dizisinin başına gelir.
void sortBySignal(int count) {
  for (int i = 0; i < count; i++) {
    order[i] = i;
  }
  for (int i = 1; i < count; i++) {
    int current = order[i];
    int j = i - 1;
    while (j >= 0 && WiFi.RSSI(order[j]) < WiFi.RSSI(current)) {
      order[j + 1] = order[j];               // Zayıf olanı aşağı kaydır
      j--;
    }
    order[j + 1] = current;
  }
}

// Bir ağı tek satırda yazar: sıra, çubuk, yüzde, dBm, kanal, ad ve şifre durumu.
void printNetwork(int rank, int index) {
  int rssi = WiFi.RSSI(index);
  int channel = WiFi.channel(index);
  bool isOpen = WiFi.encryptionType(index) == ENC_TYPE_NONE;
  String name = WiFi.SSID(index);
  if (name.length() == 0) {
    name = "gizli ag";      // Adını yayınlamayan ağ
  }

  Serial.printf("%2d  ", rank);
  printBar(signalPercent(rssi));
  Serial.printf("  %3d%%  %4d dBm  CH %2d  ", signalPercent(rssi), rssi, channel);
  Serial.print(name);
  Serial.print("  [");
  Serial.print(isOpen ? "acik" : "sifreli");
  Serial.println("]");
}

// Sıradaki taramaya kadar bekler. blinkMs 0 değilse LED bu aralıkla yanıp söner.
void waitForNextScan(unsigned long scanStart, unsigned long blinkMs) {
  bool ledOn = false;
  while (millis() - scanStart < SCAN_PERIOD_MS) {
    unsigned long left = SCAN_PERIOD_MS - (millis() - scanStart);
    if (blinkMs == 0) {
      delay(left);                           // Ağ yok: LED sönük bekler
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
  digitalWrite(PIN_LED, LED_OFF);            // LED sönük başlasın
  WiFi.mode(WIFI_STA);                       // İstasyon kipi: kart ağ kurmaz
  WiFi.disconnect();                         // Hiçbir ağa bağlanma
  delay(100);
  Serial.println();
  Serial.println("ESP8266 Wi-Fi tarayici hazir");
}

void loop() {
  unsigned long scanStart = millis();
  unsigned long blinkMs = 0;

  Serial.println();
  Serial.println("Taraniyor...");
  digitalWrite(PIN_LED, LED_ON);             // Tarama boyunca LED yanık
  int count = WiFi.scanNetworks(false, true);     // true: gizli ağlar da
  digitalWrite(PIN_LED, LED_OFF);

  if (count <= 0) {
    Serial.println("Ag bulunamadi");
  } else {
    if (count > MAX_NETWORKS) {
      count = MAX_NETWORKS;
    }
    sortBySignal(count);
    Serial.print("Bulunan ag: ");
    Serial.println(count);
    for (int i = 0; i < count; i++) {
      printNetwork(i + 1, order[i]);
    }

    // En güçlü ağ listenin başında. Sinyali ne kadar güçlüyse LED o kadar hızlı yanıp söner.
    int best = signalPercent(WiFi.RSSI(order[0]));
    blinkMs = BLINK_SLOW_MS - best * (BLINK_SLOW_MS - BLINK_FAST_MS) / 100;
    Serial.print("LED araligi (ms): ");
    Serial.println(blinkMs);
  }
  WiFi.scanDelete();                         // Tarama sonuçlarını sil

  waitForNextScan(scanStart, blinkMs);
}
