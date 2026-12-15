// ─────────────────────────────────────────
//   BlueGrays · bluegrays.com
//   Frequency Setting with Buzzer
// ─────────────────────────────────────────
// Four buttons control the buzzer: On, Off, Frequency + and Frequency -.
// Pressing On makes the buzzer play at the current frequency. The + and -
// buttons change it by 50 Hz per press (starting at 300 Hz); the frequency
// stays within 50-5000 Hz.
//
// Pins:
//   D8 -> Buzzer + (other leg to GND)
//   D7 -> On button
//   D6 -> Off button
//   D5 -> Frequency + button
//   D4 -> Frequency - button
//   Other leg to 5V, pin to GND via 220 ohm

int buzzerPin = 8;     // Buzzer output pin
int btnOn = 7;         // On button
int btnOff = 6;        // Off button
int btnIncrease = 5;   // Frequency + button
int btnDecrease = 4;   // Frequency - button
int frequency = 300;   // Start frequency (Hz)
int state = 0;         // 1 = 1 = sound on, 0 = off

void setup() {
  // Buttons as inputs, with external pull-downs
  pinMode(btnOn, INPUT);
  pinMode(btnOff, INPUT);
  pinMode(btnIncrease, INPUT);
  pinMode(btnDecrease, INPUT);
}

void loop() {
  if (digitalRead(btnOn)) {          // On: start the sound
    state = 1;
  }

  if (digitalRead(btnOff)) {         // Off: stop the sound
    state = 0;
  }

  if (digitalRead(btnIncrease)) {    // Raise the frequency by 50 Hz
    frequency = frequency + 50;
    delay(100);                      // Step slowly while held
  }

  if (digitalRead(btnDecrease)) {    // Lower the frequency by 50 Hz
    frequency = frequency - 50;
    delay(100);
  }

  frequency = constrain(frequency, 50, 5000);   // Keep it within 50-5000 Hz

  // Play or silence the buzzer by state
  if (state == 1) {
    tone(buzzerPin, frequency);
  } else {
    noTone(buzzerPin);
  }
}
