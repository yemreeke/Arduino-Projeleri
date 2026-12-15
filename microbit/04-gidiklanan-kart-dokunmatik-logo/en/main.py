# ─────────────────────────────────────────
#   BlueGrays · bluegrays.com
#   Ticklish micro:bit: A Board That Giggles When You Touch the Logo
# ─────────────────────────────────────────
# Touch the gold logo above the display and the micro:bit giggles while
# its face wiggles left and right. Take your finger away and it goes back
# to its calm face. No extra parts are needed.
#
# Pins:
#   LED -> Onboard 5x5 LED display
#   LOGO -> Touch logo
#   SPEAKER -> Onboard speaker

from microbit import *

# ============ SETTINGS ============
VOLUME = 150         # Volume, 0-255
WIGGLES = 6          # Wiggles per tickle
WIGGLE_MS = 120      # One wiggle step (ms)
LOOP_MS = 50         # Loop pause (ms)

set_volume(VOLUME)
display.show(Image.SMILE)

while True:
    if pin_logo.is_touched():
        # The sound plays in the background while the face shifts left and right.
        audio.play(Sound.GIGGLE, wait=False)
        for i in range(WIGGLES):
            display.show(Image.HAPPY.shift_left(1))
            sleep(WIGGLE_MS)
            display.show(Image.HAPPY.shift_right(1))
            sleep(WIGGLE_MS)
        display.show(Image.SMILE)
    sleep(LOOP_MS)
