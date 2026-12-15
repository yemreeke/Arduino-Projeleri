# ─────────────────────────────────────────
#   BlueGrays · bluegrays.com
#   Raspberry Pi Pico: Independent Control of 2 LEDs Using 2 Buttons (GP12-13 + GP4-5)
# ─────────────────────────────────────────
# Each button independently controls its own LED (push mode)
#
# Pins:

from machine import Pin
from time import sleep_ms

# ============ LEDS ============
led_red   = Pin(12, Pin.OUT)    # Red LED
led_green = Pin(13, Pin.OUT)    # Green LED

# ============ BUTTONS ============
btn1 = Pin(4, Pin.IN, Pin.PULL_UP)    # Red control
btn2 = Pin(5, Pin.IN, Pin.PULL_UP)    # Green control

# ============ MAIN LOOP ============
while True:
    # Independent control with ternary operator in one line
    led_red.value(1 if btn1.value() == 0 else 0)
    led_green.value(1 if btn2.value() == 0 else 0)
    sleep_ms(10)
