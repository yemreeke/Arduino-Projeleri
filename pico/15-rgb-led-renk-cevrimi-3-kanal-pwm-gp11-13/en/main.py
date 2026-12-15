# ─────────────────────────────────────────
#   BlueGrays · bluegrays.com
#   Raspberry Pi Pico RGB LED Color Cycle (3-Channel PWM, GP11-13)
# ─────────────────────────────────────────
# Color mixing on an RGB LED with three PWM channels: the LED cycles
# through 8 colors, one every 0.5 s. set_color() converts 0-255 values to
# 16-bit PWM. Set COMMON_ANODE = True for a common anode LED.
#
# Pins:
#   GP13 -> RGB LED R (with a 220 ohm resistor)
#   GP12 -> RGB LED G (with a 220 ohm resistor)
#   GP11 -> RGB LED B (with a 220 ohm resistor)
#   Common cathode -> GND

from machine import Pin, PWM
from time import sleep_ms

COMMON_ANODE = False   # True for a common anode LED

# ============ PWM CHANNELS ============
r = PWM(Pin(13)); r.freq(1000)   # Red
g = PWM(Pin(12)); g.freq(1000)   # Green
b = PWM(Pin(11)); b.freq(1000)   # Blue

# Sets the color: each channel 0-255
def set_color(red, green, blue):
    # Convert 0-255 to 16-bit (x257)
    for channel, value in ((r, red), (g, green), (b, blue)):
        if COMMON_ANODE:            # Inverted for common anode
            value = 255 - value
        channel.duty_u16(value * 257)

# ============ COLOR LIST ============
COLORS = [
    (255, 0, 0),       # Red
    (255, 165, 0),     # Orange
    (255, 255, 0),     # Yellow
    (0, 255, 0),       # Green
    (0, 255, 255),     # Cyan
    (0, 0, 255),       # Blue
    (128, 0, 128),     # Purple
    (255, 255, 255),   # White
]

# ============ MAIN LOOP ============
while True:
    # Each color stays for 0.5 s
    for k, y, m in COLORS:
        set_color(k, y, m)
        sleep_ms(500)
