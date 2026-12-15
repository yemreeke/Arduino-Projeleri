# ─────────────────────────────────────────
#   BlueGrays · bluegrays.com
#   Raspberry Pi Pico Button Toggle LED (GP14 + GP2)
# ─────────────────────────────────────────
# Each button press toggles the LED (toggle mode): press for on, press
# again for off. The code waits for the release, and a 50 ms debounce
# prevents false triggers.
#
# Pins:
#   GP14 -> Red LED (with a 220 ohm resistor)
#   GP2  -> Button (other leg to GND)

from machine import Pin
from time import sleep_ms

led    = Pin(14, Pin.OUT)
button = Pin(2, Pin.IN, Pin.PULL_UP)   # PULL_UP: pressed = 0

while True:
    # Wait for button press
    while button.value() == 1:
        sleep_ms(10)

    # Pressed: toggle the LED
    led.toggle()
    sleep_ms(50)   # Skip the press bounce

    # Wait for button release
    while button.value() == 0:
        sleep_ms(10)

    # Wait after bounce (debounce)
    sleep_ms(50)
