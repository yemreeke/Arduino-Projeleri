// ─────────────────────────────────────────
//   BlueGrays · bluegrays.com
//   Measuring Light Intensity with an LDR
// ─────────────────────────────────────────
// Reads the ambient light on A0 through a voltage divider made of an LDR
// and a 10k resistor, and prints the 0-1023 value to the Serial Monitor
// every 0.5 s. The value rises as the light gets brighter.
//
// Pins:
//   A0 -> Junction of the LDR and the 10k resistor
//   LDR other leg to 5V, 10k other leg to GND

int value;   // Light reading (0-1023)

void setup() {
  Serial.begin(9600);   // Serial at 9600 baud
}

void loop() {
  value = analogRead(A0);   // Read the LDR voltage
  Serial.print("Value: ");
  Serial.println(value);
  delay(500);               // Wait 0.5 s
}
