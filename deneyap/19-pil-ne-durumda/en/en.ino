// ─────────────────────────────────────────
//   BlueGrays · bluegrays.com
//   Battery Check with the Deneyap Kart: Show the Li-Po Battery Voltage with the RGB LED
// ─────────────────────────────────────────
// Measures the voltage of the Li-Po battery plugged into the board and
// shows it with the RGB LED: green when full, yellow around half, red when
// almost empty. Inside the board the battery line is halved by two equal
// resistors (100K + 100K) and reaches pin A8 (BAT), so the code multiplies
// the reading by 2. The Serial Monitor (115200) shows the voltage and a
// rough percentage. Battery measurement exists only on the Kart 1A v2 and
// Kart v2.
//
// Pins:
//   A8 (BAT) -> Onboard battery sense (100K/100K divider)
//   Li-Po       -> Onboard Li-Po connector (JST-PH 2.0)
//   D9 (RGBLED) -> Onboard RGB LED

// ============ SETTINGS ============
const int GOOD_MV = 3900;                 // Green at or above this (mV)
const int LOW_MV = 3600;                  // Red below this (mV)
const int EMPTY_MV = 3300;                // Voltage counted as 0 % (mV)
const int FULL_MV = 4200;                 // Voltage counted as 100 % (mV)
const int NO_BATTERY_MV = 2500;           // Below this there is no battery (mV)
const int SAMPLES = 16;                   // Readings to average
const unsigned long READ_MS = 2000;       // Time between measurements (ms)

// Writes a colour to the board's LED. Boards with an addressable LED use rgbLedWrite, the Mini uses
// a separate analogWrite for each leg. On the Deneyap Kart the red and green legs share the RX/TX
// pins of the Serial Port, so only the blue leg is used.
void setColor(uint8_t red, uint8_t green, uint8_t blue) {
#if defined(RGB_BUILTIN)
  rgbLedWrite(RGBLED, red, green, blue);
#elif defined(ARDUINO_DYDK)
  // On the Deneyap Kart the LED lights with LOW (common anode)
  analogWrite(LEDB, 255 - (green > red ? green : red));
  (void)blue;
#else
  analogWrite(LEDR, red);
  analogWrite(LEDG, green);
  analogWrite(LEDB, blue);
#endif
}

// Measures the battery voltage in millivolts: the average of 16 readings, times 2 because of the
// divider. Returns -1 on boards without a battery sense pin (BAT_VOLT_PIN not defined).
int readBatteryMv() {
#ifdef BAT_VOLT_PIN
  long sum = 0;
  for (int i = 0; i < SAMPLES; i++) {
    sum += analogReadMilliVolts(BAT_VOLT_PIN);
  }
  return sum / SAMPLES * 2;
#else
  return -1;
#endif
}

void setup() {
  Serial.begin(115200);
  setColor(0, 0, 0);                      // Start with the LED off
}

void loop() {
  int batteryMv = readBatteryMv();
  if (batteryMv < 0) {                    // No battery sense on this board
    Serial.println("This board has no battery sense");
    delay(5000);
    return;
  }
  if (batteryMv < NO_BATTERY_MV) {        // No battery plugged in
    setColor(0, 0, 0);
    Serial.println("No battery plugged in");
    delay(READ_MS);
    return;
  }

  // Rough percentage: a straight-line guess that counts 3.3 V as 0 and 4.2 V as 100.
  int percent = constrain(map(batteryMv, EMPTY_MV, FULL_MV, 0, 100), 0, 100);
  Serial.print("Battery (mV): ");
  Serial.println(batteryMv);
  Serial.print("About percent: ");
  Serial.println(percent);

  if (batteryMv >= GOOD_MV) {
    setColor(0, 64, 0);                   // Green
  } else if (batteryMv >= LOW_MV) {
    setColor(64, 40, 0);                  // Yellow
  } else {
    setColor(64, 0, 0);                   // Red
  }
  delay(READ_MS);
}
