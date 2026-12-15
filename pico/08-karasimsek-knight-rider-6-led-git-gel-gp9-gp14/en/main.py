# ─────────────────────────────────────────
#   BlueGrays · bluegrays.com
#   Raspberry Pi Pico Knight Rider LED Scanner (6 LED Back-Forth, GP9 ↔ GP14)
# ─────────────────────────────────────────
# 6 LEDs run from GP9 to GP14, then back from GP14 to GP9; the classic
# "Knight Rider" scanner effect. Same circuit as #153, different code. The
# speed is set with WAIT_MS.
#
# Pins:
#   GP9, GP10, GP11, GP12, GP13, GP14 -> 6 red LEDs (in order)
#   Each LED with 220 ohm, cathodes to GND

from machine import Pin
from time import sleep_ms

# ============ PIN / PIN ============
LED_PINS = [9, 10, 11, 12, 13, 14]               # Forward order
leds = [Pin(p, Pin.OUT) for p in LED_PINS]       # All as outputs

WAIT_MS = 100      # Delay between LEDs (ms)

# ============ HELPER ============
def all_off():
    # Turn all LEDs off
    for led in leds:
        led.value(0)

# ============ MAIN LOOP ============
while True:
    # Forward: GP9 to GP14
    for led in leds:
        all_off()
        led.value(1)
        sleep_ms(WAIT_MS)

    # Backward: GP14 to GP9 (reversed list)
    for led in reversed(leds):
        all_off()
        led.value(1)
        sleep_ms(WAIT_MS)
