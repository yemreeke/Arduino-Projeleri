// ─────────────────────────────────────────
//   BlueGrays · bluegrays.com
//   Traffic Light
// ─────────────────────────────────────────
// Traffic light cycle with red, yellow and green LEDs: red 2 s, yellow 0.3
// s, green 2 s, yellow 0.3 s, then it starts over.
//
// Pins:
//   D2 -> Red LED
//   D3 -> Yellow LED
//   D4 -> Green LED
//   Each LED with a 330 ohm resistor

void setup() {
  pinMode(2,OUTPUT);    // Red
  pinMode(3,OUTPUT);    // Yellow
  pinMode(4,OUTPUT);    // Green
}

void loop() {
  // Red on, wait 2 s
  digitalWrite(2,HIGH);
  digitalWrite(3,LOW);
  digitalWrite(4,LOW);
  delay(2000);
  // Yellow on, wait 0.3 s
  digitalWrite(2,LOW);
  digitalWrite(3,HIGH);
  digitalWrite(4,LOW);
  delay(300);
  // Green on, wait 2 s
  digitalWrite(2,LOW);
  digitalWrite(3,LOW);
  digitalWrite(4,HIGH);
  delay(2000);
  // Yellow on, then back to red
  digitalWrite(2,LOW);
  digitalWrite(3,HIGH);
  digitalWrite(4,LOW);
  delay(300);
}
