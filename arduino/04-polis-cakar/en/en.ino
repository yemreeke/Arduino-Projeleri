// ─────────────────────────────────────────
//   BlueGrays · bluegrays.com
//   LED Police Lights
// ─────────────────────────────────────────
// The red and blue LEDs each flash 3 times quickly in turn, creating a
// police strobe effect. Shows for loops and timing control.
//
// Pins:
//   D2 -> Red LED
//   D3 -> Blue LED
//   Each LED with a 330 ohm resistor

// Flash time (ms). A smaller value flashes faster
int delayTime = 60;

void setup() {
  pinMode(2,OUTPUT);  // Red
  pinMode(3,OUTPUT);  // Blue
}

void loop() {
  // Red LED flashes 3 times
  for(int i=0;i<3;i++){
    digitalWrite(2,HIGH);
    delay(delayTime);
    digitalWrite(2,LOW);
    delay(delayTime);
  }

  // Blue LED flashes 3 times
  for(int i=0;i<3;i++){
    digitalWrite(3,HIGH);
    delay(delayTime);
    digitalWrite(3,LOW);
    delay(delayTime);
  }
}
