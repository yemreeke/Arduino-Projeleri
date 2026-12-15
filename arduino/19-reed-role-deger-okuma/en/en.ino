// ─────────────────────────────────────────
//   BlueGrays · bluegrays.com
//   Reading a Reed Switch
// ─────────────────────────────────────────
// Reads the reed switch module's digital output once a second and prints
// it to the Serial Monitor. The module has a pull-down resistor: with a
// magnet nearby the contact closes and the value is 1, otherwise 0.
//
// Pins:
//   D2 -> Reed module S (signal)
//   Module middle pin to 5V, - pin to GND

const int reedRelayPin = 2;   // Reed module input

void setup() {
  Serial.begin(9600);             // Serial at 9600 baud
  pinMode(reedRelayPin, INPUT);   // The module has its own pull-down
}

void loop() {
  int sensorValue = digitalRead(reedRelayPin);   // 1 = magnet, 0 = none

  Serial.print("Value: ");
  Serial.println(sensorValue);

  delay(1000);   // Wait 1 s
}
