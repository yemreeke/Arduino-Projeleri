# ─────────────────────────────────────────
#   BlueGrays · bluegrays.com
#   Raspberry Pi Pico Button Controlled LED (Push, GP14 + GP2)
# ─────────────────────────────────────────
# The LED is on while the button is held and off when released (push
# mode). The button is read with the internal PULL_UP: 0 when pressed, 1
# when released.
#
# Pins:
#   GP14 -> Red LED (with a 220 ohm resistor)
#   GP2  -> Button (other leg to GND)

from machine import Pin
from time import sleep_ms

# ============ PIN / PIN ============
led    = Pin(14, Pin.OUT)
button = Pin(2, Pin.IN, Pin.PULL_UP)   # PULL_UP: pressed = 0

# ============ MAIN LOOP ============
while True:
    if button.value() == 0:      # Pressed
        led.value(1)
    else:                        # Released
        led.value(0)
    sleep_ms(10)
