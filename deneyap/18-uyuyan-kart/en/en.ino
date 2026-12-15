// ─────────────────────────────────────────
//   BlueGrays · bluegrays.com
//   Sleeping Board with the Deneyap Kart: Deep Sleep, Button Wake Up and RTC Memory
// ─────────────────────────────────────────
// The board wakes up, shows with the LED how many times it has woken, then
// goes into deep sleep and uses almost no energy. Pressing the button
// wakes it. The wake count is kept in RTC memory, which is not erased
// during sleep. The LED shows tens with long blinks and ones with short
// blinks. On the Kart G the button cannot wake the chip from deep sleep,
// so light sleep is used. The Serial Monitor (115200) shows the wake
// reason.
//
// Pins:
//   D15 (GPKEY) -> Onboard button, wakes the board
//   D9 (RGBLED) -> Onboard RGB LED

const uint8_t PIN_BUTTON = GPKEY;
const uint8_t PIN_LED = LED_BUILTIN;
// On the Deneyap Kart the LED lights with LOW (common anode)
#ifdef ARDUINO_DYDK
const uint8_t LED_ON = LOW;
const uint8_t LED_OFF = HIGH;
#else
const uint8_t LED_ON = HIGH;
const uint8_t LED_OFF = LOW;
#endif

// ============ SETTINGS ============
const unsigned long LONG_BLINK_MS = 700;  // Blink for tens (ms)
const unsigned long SHORT_BLINK_MS = 200; // Blink for ones (ms)
const unsigned long GAP_MS = 300;         // Gap between blinks (ms)

// RTC_DATA_ATTR keeps the variable in RTC memory: it survives deep sleep and is only reset when the
// power goes off or RES is pressed.
RTC_DATA_ATTR int wakeCount = 0;

// Turn the LED on and off once
void blink(unsigned long onMs) {
  digitalWrite(PIN_LED, LED_ON);
  delay(onMs);
  digitalWrite(PIN_LED, LED_OFF);
  delay(GAP_MS);
}

// Checks why the board woke, counts it, writes it to the Serial Port and shows it with the LED.
void handleWake() {
  esp_sleep_wakeup_cause_t cause = esp_sleep_get_wakeup_cause();
  if (cause == ESP_SLEEP_WAKEUP_UNDEFINED) {
    Serial.println("Board powered on");
  } else {
    wakeCount++;
    Serial.print("Woken by the button, count: ");
    Serial.println(wakeCount);
  }
  for (int i = 0; i < wakeCount / 10; i++) blink(LONG_BLINK_MS);   // Tens
  for (int i = 0; i < wakeCount % 10; i++) blink(SHORT_BLINK_MS);  // Ones
}

// Goes to sleep once the button is released. Sleeping while it is held would wake it at once.
void goToSleep() {
  while (digitalRead(PIN_BUTTON) == LOW) {
    delay(10);
  }
  Serial.println("Sleeping, press the button to wake me");
  Serial.flush();
  digitalWrite(PIN_LED, LED_OFF);
#if SOC_PM_SUPPORT_EXT0_WAKEUP
  // Deep sleep: wake when GPKEY goes LOW. After waking the board restarts and runs setup again.
  esp_sleep_enable_ext0_wakeup((gpio_num_t)PIN_BUTTON, 0);
  esp_deep_sleep_start();
#else
  // The Kart G (ESP32-C3) only wakes from deep sleep on GPIO0-5 and its button is on GPIO9. So it
  // uses light sleep: the code carries on where it stopped when it wakes.
  gpio_wakeup_enable((gpio_num_t)PIN_BUTTON, GPIO_INTR_LOW_LEVEL);
  esp_sleep_enable_gpio_wakeup();
  esp_light_sleep_start();
#endif
}

void setup() {
  Serial.begin(115200);
  pinMode(PIN_BUTTON, INPUT_PULLUP);      // HIGH while not pressed
  pinMode(PIN_LED, OUTPUT);
  digitalWrite(PIN_LED, LED_OFF);         // Start with the LED off
  delay(1000);                            // Let the Serial Port connect
  handleWake();
}

void loop() {
  goToSleep();
  handleWake();                           // Only after light sleep
}
