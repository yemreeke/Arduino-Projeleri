# ─────────────────────────────────────────
#   BlueGrays · bluegrays.com
#   micro:bit Name Badge: Scrolling Text on the LED Display
# ─────────────────────────────────────────
# Your name scrolls across the LED display from right to left, then a
# happy face shows and it all starts again. Clip the board on with a
# battery pack and it is a name badge. No extra parts are needed.
#
# Pins:
#   LED -> Onboard 5x5 LED display

from microbit import *

# ============ SETTINGS ============
NAME = "ADA"         # Write your own name here
SCROLL_MS = 120      # Scroll speed: a smaller number is faster
FACE_MS = 1500       # How long the face stays on (ms)

while True:
    display.scroll(NAME, delay=SCROLL_MS)
    display.show(Image.HAPPY)
    sleep(FACE_MS)
