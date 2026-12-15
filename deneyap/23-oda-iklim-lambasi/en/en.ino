// ─────────────────────────────────────────
//   BlueGrays · bluegrays.com
//   Room Climate Lamp with the Deneyap Kart: Temperature and Humidity with a DHT11, Blue When Cold and Red When Hot
// ─────────────────────────────────────────
// The DHT11 sensor measures the temperature and humidity of the room. The
// board's RGB LED is blue in a cool room, purple as it warms up and red in
// a hot room. The Serial Monitor (115200) shows the temperature and
// humidity every two seconds. Library: "DHT sensor library" (Adafruit).
//
// Pins:
//   D0          -> DHT11 DATA
//   3V3         -> DHT11 VCC
//   GND         -> DHT11 GND
//   D9 (RGBLED) -> Onboard RGB LED

#include <DHT.h>

const uint8_t PIN_DHT = D0;
DHT dht(PIN_DHT, DHT11);

// ============ SETTINGS ============
const float COLD_C = 18.0;                // Full blue at or below this
const float HOT_C = 28.0;                 // Full red at or above this
const uint8_t MAX_LEVEL = 64;             // Max brightness (0-255)
const unsigned long READ_MS = 2000;       // DHT11 can be read at most once a second

// Writes a colour to the board's LED. On the Deneyap Kart the red and green legs are the RX/TX pins
// of the Serial Port, so only the blue leg is used: bright when cool, dark when hot.
void setColor(uint8_t red, uint8_t green, uint8_t blue) {
#if defined(RGB_BUILTIN)
  rgbLedWrite(RGBLED, red, green, blue);
#elif defined(ARDUINO_DYDK)
  // On the Deneyap Kart the LED lights with LOW (common anode)
  analogWrite(LEDB, 255 - blue);
  (void)red;
  (void)green;
#else
  analogWrite(LEDR, red);
  analogWrite(LEDG, green);
  analogWrite(LEDB, blue);
#endif
}

void setup() {
  Serial.begin(115200);
  dht.begin();
  setColor(0, 0, 0);                      // Start with the LED off
}

void loop() {
  delay(READ_MS);                         // The sensor also needs 2 s at startup

  float tempC = dht.readTemperature();
  float humidity = dht.readHumidity();
  if (isnan(tempC) || isnan(humidity)) {  // Reading failed
    Serial.println("Sensor not read, check the wires");
    setColor(0, 0, 0);
    return;
  }

  Serial.print("Temperature (°C): ");
  Serial.println(tempC, 1);
  Serial.print("Humidity (percent): ");
  Serial.println(humidity, 0);

  // Scale the temperature to 0-1: 0 at COLD_C, 1 at HOT_C. Values in between mix blue and red.
  float ratio = (tempC - COLD_C) / (HOT_C - COLD_C);
  ratio = constrain(ratio, 0.0, 1.0);
  uint8_t red = ratio * MAX_LEVEL;
  uint8_t blue = MAX_LEVEL - red;
  setColor(red, 0, blue);
}
