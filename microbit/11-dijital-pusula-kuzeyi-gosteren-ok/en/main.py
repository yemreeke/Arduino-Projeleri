# ─────────────────────────────────────────
#   BlueGrays · bluegrays.com
#   micro:bit Digital Compass: Arrow to North
# ─────────────────────────────────────────
# The board finds north with its built-in compass and the arrow on the LED
# display always points north. Turn the board and the arrow turns too. On
# the first run you tilt the board to fill the display: that sets up the
# compass. No extra parts are needed.
#
# Pins:
#   LED -> Onboard 5x5 LED display
#   COMPASS -> Onboard compass

from microbit import *

# ============ SETTINGS ============
LOOP_MS = 100        # Loop pause (ms)

while True:
    heading = compass.heading()          # 0-359 degrees, 0 = north
    # North is this many degrees clockwise from the top of the board.
    turn = (360 - heading) % 360
    # There are eight arrows, one for each 45 degree slice; pick the closest one.
    arrow = ((turn + 22) // 45) % 8
    display.show(Image.ALL_ARROWS[arrow])
    sleep(LOOP_MS)
