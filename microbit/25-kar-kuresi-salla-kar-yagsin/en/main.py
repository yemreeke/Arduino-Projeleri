# ─────────────────────────────────────────
#   BlueGrays · bluegrays.com
#   micro:bit Snow Globe: Shake It and Let It Snow
# ─────────────────────────────────────────
# The snowflakes lie in a pile at the bottom of the display. Shake the
# board: the flakes swirl around, then slowly drift down, sliding a little
# to the side, and pile up again. No extra parts are needed.
#
# Pins:
#   LED -> Onboard 5x5 LED display
#   ACCEL -> Onboard accelerometer

from microbit import *
import random

# ============ SETTINGS ============
SWIRL_MS = 1500      # How long the snow swirls after a shake (ms)
FALL_MS = 250        # Time for one step of the falling snow (ms)

# Each flake is [x, y]; at the start they are piled at the bottom: a full bottom row and three
# flakes above it.
flakes = [[0, 4], [1, 4], [2, 4], [3, 4], [4, 4], [1, 3], [2, 3], [3, 3]]


def empty(x, y):
    return all(f[0] != x or f[1] != y for f in flakes)


def draw():
    # A flake that has landed is bright (9), a falling one is dim (5).
    img = Image(5, 5)
    for x, y in flakes:
        landed = y == 4 or not empty(x, y + 1)
        img.set_pixel(x, y, 9 if landed else 5)
    display.show(img)


def scatter():
    # Spread the flakes to random places without two on the same spot.
    for f in flakes:
        f[0], f[1] = -1, -1
    for f in flakes:
        x, y = random.randint(0, 4), random.randint(0, 4)
        while not empty(x, y):
            x, y = random.randint(0, 4), random.randint(0, 4)
        f[0], f[1] = x, y


draw()

while True:
    if accelerometer.was_gesture("shake"):
        end = running_time() + SWIRL_MS
        while running_time() < end:
            scatter()
            draw()
            sleep(100)
    # Lower flakes first: each flake drops one row and sometimes slides to one side.
    for f in sorted(flakes, key=lambda f: -f[1]):
        x, y = f
        if y < 4:
            side = min(4, max(0, x + random.choice((-1, 0, 0, 1))))
            if empty(side, y + 1):
                f[0], f[1] = side, y + 1
            elif empty(x, y + 1):
                f[1] = y + 1
    draw()
    sleep(FALL_MS)
