# ─────────────────────────────────────────
#   BlueGrays · bluegrays.com
#   micro:bit Night Light: Sun or Moon
# ─────────────────────────────────────────
# The LED display also measures the light around it. In a bright room it
# shows a sun; when it gets dark a bright moon appears and works as a
# night light. No extra parts are needed.
#
# Pins:
#   LED -> Onboard 5x5 LED display, also senses light

from microbit import *

# ============ SETTINGS ============
DARK_LEVEL = 40      # Below this counts as dark, 0-255
CHECK_MS = 500       # Wait between readings (ms)

SUN = Image("90909:09990:99999:09990:90909")
MOON = Image("09990:99900:99000:99900:09990")

while True:
    light = display.read_light_level()
    if light < DARK_LEVEL:
        display.show(MOON)
    else:
        display.show(SUN)
    sleep(CHECK_MS)
