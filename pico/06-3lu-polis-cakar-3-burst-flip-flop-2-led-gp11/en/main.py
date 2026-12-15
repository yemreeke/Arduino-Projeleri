# ─────────────────────────────────────────
#   BlueGrays · bluegrays.com
#   Raspberry Pi Pico 3-Burst Police Flip-Flop (2 LED GP11 + GP12)
# ─────────────────────────────────────────
# A 3-burst pattern with two LEDs: red flashes 3 times quickly, then blue
# 3 times, and again. Same circuit as #151, different rhythm. BURST_COUNT,
# FLASH_MS and GAP_MS let you try other patterns such as ambulance or fire
# truck.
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

# ============ SETTINGS ============
BURST_COUNT = 3     # Flashes per color
FLASH_MS    = 60    # Single flash duration (ms)
GAP_MS      = 200   # Gap between colors (ms)

def burst(led, count, duration_ms):
    """
    Flash LED 'count' times rapidly
    """
    for _ in range(count):
        led.value(1)
        sleep_ms(duration_ms)
        led.value(0)
        sleep_ms(duration_ms)

print("== BlueGrays · bluegrays.com ==")
print("3-Burst Police Flip-Flop")
print("Red: GP11 | Blue: GP12  |  3 flash burst per color")

# ============ MAIN LOOP ============
while True:
    # Red flashes 3 times
    burst(red_led, BURST_COUNT, FLASH_MS)
    print("[BURST] RED 3x")
    sleep_ms(GAP_MS)

    # Blue flashes 3 times
    burst(blue_led, BURST_COUNT, FLASH_MS)
    print("[BURST] BLUE 3x")
    sleep_ms(GAP_MS)
