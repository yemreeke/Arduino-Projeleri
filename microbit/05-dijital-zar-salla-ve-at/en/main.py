# ─────────────────────────────────────────
#   BlueGrays · bluegrays.com
#   micro:bit Digital Dice: Shake to Roll
# ─────────────────────────────────────────
# Shake the board: the dice rolls for a moment, then stops on a random
# face from 1 to 6. The accelerometer inside the board feels the shake. No
# extra parts are needed.
#
# Pins:
#   LED -> Onboard 5x5 LED display
#   ACCEL -> Onboard accelerometer

from microbit import *
import random

# ============ SETTINGS ============
ROLL_STEPS = 8       # Faces shown while rolling
ROLL_MS = 80         # Time for each face (ms)
LOOP_MS = 50         # Loop pause (ms)

# The six faces of the dice. Each row is one row of the display; 9 is a lit LED, 0 is off.
DICE = [
    Image("00000:00000:00900:00000:00000"),
    Image("00009:00000:00000:00000:90000"),
    Image("00009:00000:00900:00000:90000"),
    Image("90009:00000:00000:00000:90009"),
    Image("90009:00000:00900:00000:90009"),
    Image("90009:00000:90009:00000:90009"),
]

display.show(DICE[0])

while True:
    if accelerometer.was_gesture("shake"):
        for i in range(ROLL_STEPS):
            display.show(random.choice(DICE))
            sleep(ROLL_MS)
        display.show(random.choice(DICE))    # Result
    sleep(LOOP_MS)
