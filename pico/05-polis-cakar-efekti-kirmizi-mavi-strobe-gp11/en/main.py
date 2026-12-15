# ─────────────────────────────────────────
#   BlueGrays · bluegrays.com
#   Raspberry Pi Pico Police Strobe Light Effect (Red + Blue, GP11 + GP12)
# ─────────────────────────────────────────
# Two LEDs alternate (flip-flop): red is on while blue is off, and they
# swap every 0.3 s. The speed is set with WAIT_MS.
#
# Pins:
#   GP11 -> Red LED (with a 220 ohm resistor)
#   GP12 -> Blue LED (with a 220 ohm resistor)
#   LED katotlari -> LED cathodes -> GND

from machine import Pin
from time import sleep_ms

# ============ PIN / PIN ============
red_led  = Pin(11, Pin.OUT)      # Red LED
blue_led = Pin(12, Pin.OUT)      # Blue LED

WAIT_MS = 300      # Switch delay (ms)

print("== BlueGrays · bluegrays.com ==")
print("Simple Police Alternating")
print("Red: GP11 | Blue: GP12")

# ============ MAIN LOOP ============
while True:
    # Red on, blue off
    red_led.value(1)
    blue_led.value(0)
    print("[FLIP] RED")
    sleep_ms(WAIT_MS)

    # Blue on, red off
    red_led.value(0)
    blue_led.value(1)
    print("[FLIP] BLUE")
    sleep_ms(WAIT_MS)
