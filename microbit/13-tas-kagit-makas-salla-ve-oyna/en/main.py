# ─────────────────────────────────────────
#   BlueGrays · bluegrays.com
#   micro:bit Rock Paper Scissors: Shake to Play
# ─────────────────────────────────────────
# Shake the board: the display counts 3, 2, 1 and then shows rock, paper
# or scissors at random. Shake at the same time as a friend and see who
# wins. No extra parts are needed.
#
# Pins:
#   LED -> Onboard 5x5 LED display
#   ACCEL -> Onboard accelerometer

from microbit import *
import random

# ============ SETTINGS ============
COUNT_MS = 400       # Time each number stays on (ms)
LOOP_MS = 50         # Loop pause (ms)

# Rock is a small filled square, paper a big empty square and scissors a built-in image.
ROCK = Image("00000:09990:09990:09990:00000")
PAPER = Image("99999:90009:90009:90009:99999")
HANDS = [ROCK, PAPER, Image.SCISSORS]

display.show(Image.TARGET)

while True:
    if accelerometer.was_gesture("shake"):
        for number in [3, 2, 1]:
            display.show(number)
            sleep(COUNT_MS)
        display.show(random.choice(HANDS))   # Result
    sleep(LOOP_MS)
