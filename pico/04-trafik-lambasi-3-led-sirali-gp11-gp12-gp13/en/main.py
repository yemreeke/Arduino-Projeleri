# ─────────────────────────────────────────
#   BlueGrays · bluegrays.com
#   Raspberry Pi Pico Traffic Light Simulator (3 LEDs Sequential, GP11/GP12/GP13)
# ─────────────────────────────────────────
# A real traffic light cycle with red, yellow and green LEDs: green 4 s,
# yellow 1.5 s, red 3 s, then red + yellow 1 s (European style start). A
# helper function that turns all LEDs off avoids repeated code.
#
# Pins:
#   GP11 -> Green LED
#   GP12 -> Yellow LED
#   GP13 -> Red LED (each LED with 220 ohm)
#   LED katotlari -> LED cathodes -> GND

from machine import Pin
from time import sleep

# ============ PIN / PIN ============
# Traffic light pins (adjacent GP11-GP12-GP13)
green_led  = Pin(11, Pin.OUT)      # Green LED: GO
yellow_led = Pin(12, Pin.OUT)      # Yellow LED: READY
red_led    = Pin(13, Pin.OUT)      # Red LED: STOP

# ============ HELPER FUNCTION ============
def all_off():
    """
    Turn off all LEDs (DRY principle: avoid repetition)
    """
    green_led.value(0)
    yellow_led.value(0)
    red_led.value(0)

print("== BlueGrays · bluegrays.com ==")
print("Traffic Light")
print("Green: GP11 | Yellow: GP12 | Red: GP13")

# ============ MAIN LOOP ============
while True:
    # GREEN: GO (4 s)
    all_off()
    green_led.value(1)
    print("[TRAFFIC] GREEN — GO")
    sleep(4)

    # YELLOW: READY (1.5 s)
    all_off()
    yellow_led.value(1)
    print("[TRAFFIC] YELLOW — READY")
    sleep(1.5)

    # RED: STOP (3 s)
    all_off()
    red_led.value(1)
    print("[TRAFFIC] RED — STOP")
    sleep(3)

    # RED + YELLOW: STARTING (1 s), European style
    # Starting phase: the driver puts the car in gear
    yellow_led.value(1)
    print("[TRAFFIC] RED+YELLOW — STARTING")
    sleep(1)
