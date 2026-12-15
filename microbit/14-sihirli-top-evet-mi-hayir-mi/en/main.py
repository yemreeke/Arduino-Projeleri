# ─────────────────────────────────────────
#   BlueGrays · bluegrays.com
#   micro:bit Magic Ball: Yes or No
# ─────────────────────────────────────────
# Think of a yes or no question and shake the board. The ball thinks for a
# moment and then answers: a tick means yes, a cross means no and a
# confused face means maybe. Each answer has its own tone. No extra parts
# are needed.
#
# Pins:
#   LED -> Onboard 5x5 LED display
#   ACCEL -> Onboard accelerometer
#   SPEAKER -> Onboard speaker

from microbit import *
import music
import random

# ============ SETTINGS ============
VOLUME = 150         # Volume, 0-255
THINK_MS = 100       # Time for each frame while thinking (ms)
BEEP_MS = 300        # Length of the answer tone (ms)
LOOP_MS = 50         # Loop pause (ms)

# The answers and their tones are in the same order: yes is high, no is low and maybe is in between.
ANSWERS = [Image.YES, Image.NO, Image.CONFUSED]
TONES = [880, 220, 440]

set_volume(VOLUME)
display.show(8)

while True:
    if accelerometer.was_gesture("shake"):
        display.show(Image.ALL_CLOCKS, delay=THINK_MS)
        pick = random.randrange(3)
        display.show(ANSWERS[pick])
        music.pitch(TONES[pick], BEEP_MS)
    sleep(LOOP_MS)
