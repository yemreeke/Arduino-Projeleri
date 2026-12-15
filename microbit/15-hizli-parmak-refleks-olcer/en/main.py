# ─────────────────────────────────────────
#   BlueGrays · bluegrays.com
#   micro:bit Fast Finger: Reaction Timer
# ─────────────────────────────────────────
# Press button A and wait. At a random moment the whole display lights up:
# press A as fast as you can. Your reaction time scrolls past in
# milliseconds. Press too early and you get a cross. No extra parts are
# needed.
#
# Pins:
#   LED -> Onboard 5x5 LED display
#   P5 -> Onboard button A
#   SPEAKER -> Onboard speaker

from microbit import *
import music
import random

# ============ SETTINGS ============
VOLUME = 150         # Volume, 0-255
WAIT_MIN_MS = 1500   # Shortest wait (ms)
WAIT_MAX_MS = 4000   # Longest wait (ms)
LOOP_MS = 50         # Loop pause (ms)

FULL = Image("99999:99999:99999:99999:99999")

set_volume(VOLUME)

while True:
    display.show(Image.ARROW_W)              # Press A
    while not button_a.was_pressed():
        sleep(LOOP_MS)
    display.show(Image.DIAMOND_SMALL)        # Get ready
    sleep(random.randint(WAIT_MIN_MS, WAIT_MAX_MS))
    if button_a.was_pressed():               # Pressed too early
        display.show(Image.NO)
        music.pitch(220, 500)
        sleep(1000)
    else:
        display.show(FULL)
        start = running_time()
        while not button_a.was_pressed():
            sleep(1)
        reaction = running_time() - start    # Reaction time (ms)
        music.pitch(880, 100)
        display.scroll(reaction)
