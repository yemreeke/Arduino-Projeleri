# ─────────────────────────────────────────
#   BlueGrays · bluegrays.com
#   Raspberry Pi Pico Chasing LED (6 LEDs, GP14 → GP9)
# ─────────────────────────────────────────
# 6 LEDs light up one by one from GP14 to GP9 ("chasing light" animation).
# The speed is set with WAIT_MS: 50 ms fast, 500 ms slow.
#
# Pins:
#   GP14, GP13, GP12, GP11, GP10, GP9 -> 6 red LEDs (in order)
#   Each LED with 220 ohm, cathodes to GND

from machine import Pin
from time import sleep_ms

# ============ PIN / PIN ============
LED_PINS = [14, 13, 12, 11, 10, 9]               # Lighting order
leds = [Pin(p, Pin.OUT) for p in LED_PINS]       # All as outputs

WAIT_MS = 120      # Delay between LEDs (ms)

# ============ HELPER ============
def all_off():
    # Turn all LEDs off
    for led in leds:
        led.value(0)

# ============ MAIN LOOP ============
while True:
    # Only one LED is on at each step
    for led in leds:
        all_off()
        led.value(1)
        sleep_ms(WAIT_MS)
