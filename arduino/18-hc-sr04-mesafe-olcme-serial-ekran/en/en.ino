// ─────────────────────────────────────────
//   BlueGrays · bluegrays.com
//   HC-SR04 Distance Measurement (Serial Display)
// ─────────────────────────────────────────
// Measures distance with the HC-SR04 ultrasonic sensor and prints results
// between 3 and 100 cm to the Serial Monitor in cm every 0.5 s.
//
// Pins:
//   D7 -> HC-SR04 Trig
//   D6 -> HC-SR04 Echo
//   HC-SR04 VCC to 5V, GND to GND

int echoPin = 6;        // Echo input
int trigPin = 7;        // Trigger output
int maxDistance = 100;  // Largest distance shown (cm)
int minDistance = 3;    // Smallest distance shown (cm)

void setup() {
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
  Serial.begin(9600);
}

void loop() {
  // A 10 us trigger pulse sends the sound burst
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  // How long Echo stays HIGH (us) is the round-trip time. Sound travels at 0.034 cm/us; halving the
  // path gives the distance
  unsigned long duration = pulseIn(echoPin, HIGH);
  double totalPath = (double)duration * 0.034;
  int distance = totalPath / 2;

  // Print only inside the valid range
  if (distance > minDistance && distance < maxDistance) {
    Serial.print("Distance: ");
    Serial.print(distance);
    Serial.println("cm");
  }

  delay(500);   // Wait 0.5 s
}
