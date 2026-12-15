// ─────────────────────────────────────────
//   BlueGrays · bluegrays.com
//   mBot Dark Alarm: A Buzzer That Sounds When the Light Goes Out
// ─────────────────────────────────────────
// The light sensor on the mBot's board measures the ambient light. When it
// gets dark the buzzer sounds with repeated beeps; when it gets bright it
// goes quiet. No extra parts are needed.
//
// Pins:
//   D8 -> Onboard buzzer
//   A6 (PORT_6) -> Onboard light sensor

#include <MeMCore.h>

// ============ SETTINGS ============
const int DARK_LIMIT = 300;               // Below this value the alarm starts
const int BRIGHT_LIMIT = 450;             // Above this value the alarm stops
const uint16_t ALARM_HZ = 880;            // Beep frequency (Hz)
const unsigned long BEEP_MS = 200;        // Length of one beep (ms)
const unsigned long GAP_MS = 200;         // Silence between two notes (ms)
const unsigned long READ_MS = 100;        // Time between readings (ms)

MeBuzzer buzzer;
MeLightSensor lightSensor(PORT_6);
bool alarmOn = false;                     // Is the alarm sounding right now

void setup() {
  Serial.begin(9600);
}

void loop() {
  int light = lightSensor.read();         // 0 dark, 1023 very bright
  Serial.println(light);
  // The alarm starts only below the dark limit and stops only above the bright limit.
  if (!alarmOn && light < DARK_LIMIT) {
    alarmOn = true;
  } else if (alarmOn && light > BRIGHT_LIMIT) {
    alarmOn = false;
  }
  if (alarmOn) {
    buzzer.tone(ALARM_HZ, BEEP_MS);
    delay(GAP_MS);
  } else {
    delay(READ_MS);
  }
}
