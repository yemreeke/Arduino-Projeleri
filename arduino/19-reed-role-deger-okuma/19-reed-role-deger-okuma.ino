// ─────────────────────────────────────────
//   BlueGrays · bluegrays.com
//   Reed Röle Değer Okuma
// ─────────────────────────────────────────
// Reed röle modülünün dijital çıkışını saniyede bir okuyup Serial
// Monitor'e yazar. Modülde pull-down direnci var: mıknatıs yakınken kontak
// kapanır ve değer 1, uzakken 0 olur.
//
// Pinler:
//   D2 -> Reed modül S (sinyal)
//   Modül orta pin 5V'a, - pini GND'ye

const int reedRelayPin = 2;   // Reed modül girişi

void setup() {
  Serial.begin(9600);             // Seri haberleşme 9600 baud
  pinMode(reedRelayPin, INPUT);   // Modülün kendi pull-down'ı var
}

void loop() {
  int sensorValue = digitalRead(reedRelayPin);   // 1 = mıknatıs var, 0 = yok

  Serial.print("Value: ");
  Serial.println(sensorValue);

  delay(1000);   // 1 sn bekle
}
