# ─────────────────────────────────────────
#   BlueGrays · bluegrays.com
#   micro:bit Pocket Thermometer
# ─────────────────────────────────────────
# The board measures the temperature with its built-in sensor and shows it
# as a rising column: each row is 5 degrees. Press button A and the
# temperature scrolls as a number. No extra parts are needed.
#
# Pins:
#   LED -> Onboard 5x5 LED display
#   P5 -> Onboard button A

from microbit import *

# ============ SETTINGS ============
BASE_TEMP = 10       # Temperature of the bottom row (C)
STEP_TEMP = 5        # Degrees per row
CHECK_MS = 500       # Wait between readings (ms)


# Lights 1 to 5 rows from the bottom up, depending on the temperature.
def show_column(temp):
    rows = (temp - BASE_TEMP) // STEP_TEMP + 1
    rows = max(1, min(5, rows))
    display.clear()
    for row in range(rows):
        display.set_pixel(2, 4 - row, 9)


while True:
    temp = temperature()
    if button_a.was_pressed():
        display.scroll(str(temp) + "C")
    show_column(temp)
    sleep(CHECK_MS)
