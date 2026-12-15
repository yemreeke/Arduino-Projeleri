# ─────────────────────────────────────────
#   BlueGrays · bluegrays.com
#   micro:bit Hourglass: Flip It and the Sand Flows
# ─────────────────────────────────────────
# Hold the board upright with the logo on top: the ten grains of sand at
# the top fall one by one, and after 30 seconds they are all at the bottom
# and the speaker rings. Turn the board upside down and the sand starts to
# flow again. No extra parts are needed.
#
# Pins:
#   LED -> Onboard 5x5 LED display
#   ACCEL -> Onboard accelerometer
#   SPEAKER -> Onboard speaker

from microbit import *
import music

# ============ SETTINGS ============
GRAINS = 10          # Number of grains of sand
STEP_MS = 3000       # One grain every 3 s: 10 x 3 s = 30 s
NECK_MS = 300        # How long a grain shows in the neck (ms)
FLIP_LEVEL = 300     # Past this tilt the board is flipped (mg)

# The places in the lower chamber in the order they fill: the bottom row first, then the row above.
# The upper chamber is its mirror image.
SLOTS = [(2, 4), (1, 4), (3, 4), (0, 4), (4, 4), (2, 3), (1, 3), (3, 3), (0, 3), (4, 3)]

upper = GRAINS
flipped = False


def draw(neck):
    # When the board is flipped every dot turns by 180 degrees, so the sand still falls down.
    img = Image(5, 5)
    dots = []
    for i in range(GRAINS):
        x, y = SLOTS[i]
        if i < GRAINS - upper:
            dots.append((x, y))
        if i < upper:
            dots.append((4 - x, 4 - y))
    if neck:
        dots.append((2, 2))
    for x, y in dots:
        if flipped:
            x, y = 4 - x, 4 - y
        img.set_pixel(x, y, 9)
    display.show(img)


draw(False)
last = running_time()

while True:
    tilt = accelerometer.get_y()
    if (tilt > FLIP_LEVEL and not flipped) or (tilt < -FLIP_LEVEL and flipped):
        flipped = not flipped
        upper = GRAINS - upper
        last = running_time()
        draw(False)
    if upper > 0 and running_time() - last >= STEP_MS:
        draw(True)
        sleep(NECK_MS)
        upper -= 1
        last += STEP_MS
        draw(False)
        if upper == 0:
            music.play(music.BA_DING)
    sleep(50)
