# ─────────────────────────────────────────
#   BlueGrays · bluegrays.com
#   micro:bit Coin Flip: The Spinning Coin
# ─────────────────────────────────────────
# Touch the gold logo: the coin spins on the display and lands on heads or
# tails. A happy face is heads and a diamond is tails. Button A shows how
# many heads came up and button B how many tails. No extra parts are
# needed.
#
# Pins:
#   LED -> Onboard 5x5 LED display
#   P5 -> Onboard button A
#   P11 -> Onboard button B
#   LOGO -> Touch logo

from microbit import *
import random

# ============ SETTINGS ============
SPINS = 3            # How many times the coin turns
SPIN_MS = 80         # Time for one spin frame (ms)
LOOP_MS = 50         # Loop pause (ms)

# The spinning coin: seen from the front, then from the side and last on its edge.
COIN = Image("09990:90009:90009:90009:09990")
SIDE = Image("00900:09090:09090:09090:00900")
EDGE = Image("00900:00900:00900:00900:00900")
SPIN = [COIN, SIDE, EDGE, SIDE]

heads = 0
tails = 0
display.show(COIN)

while True:
    if pin_logo.is_touched():
        for turn in range(SPINS):
            display.show(SPIN, delay=SPIN_MS)
        if random.randint(0, 1) == 1:
            heads += 1
            display.show(Image.HAPPY)        # Heads
        else:
            tails += 1
            display.show(Image.DIAMOND)      # Tails
    elif button_a.was_pressed():
        display.scroll(heads)
        display.show(COIN)
    elif button_b.was_pressed():
        display.scroll(tails)
        display.show(COIN)
    sleep(LOOP_MS)
