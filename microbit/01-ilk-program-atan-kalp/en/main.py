# ─────────────────────────────────────────
#   BlueGrays · bluegrays.com
#   First Program with micro:bit: Beating Heart
# ─────────────────────────────────────────
# A big and a small heart take turns on the micro:bit's LED display. Like
# a real heart it beats twice in a row, then rests for a moment. No extra
# parts are needed.
#
# Pins:
#   LED -> Onboard 5x5 LED display

from microbit import *

# ============ SETTINGS ============
BEAT_MS = 120        # Half of one beat (ms)
REST_MS = 520        # Rest between two heartbeats (ms)


# One beat: the heart grows, then shrinks.
def beat():
    display.show(Image.HEART)
    sleep(BEAT_MS)
    display.show(Image.HEART_SMALL)
    sleep(BEAT_MS)


while True:
    beat()
    beat()
    sleep(REST_MS)   # Rest
