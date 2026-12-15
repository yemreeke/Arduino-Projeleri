# ─────────────────────────────────────────
#   BlueGrays · bluegrays.com
#   micro:bit Countdown Rocket
# ─────────────────────────────────────────
# Press button B: the display counts down from 9 to 1 with a tick every
# second. When the count ends the rocket flies off the top of the display
# while the tone climbs higher. No extra parts are needed.
#
# Pins:
#   LED -> Onboard 5x5 LED display
#   P11 -> Onboard button B
#   SPEAKER -> Onboard speaker

from microbit import *
import music

# ============ SETTINGS ============
VOLUME = 150         # Volume, 0-255
COUNT_FROM = 9       # The number the countdown starts from
TICK_MS = 100        # Length of the tick (ms)
STEP_MS = 150        # Time to rise one row (ms)
LOOP_MS = 50         # Loop pause (ms)

ROCKET = Image("00900:09990:09990:09990:90909")

set_volume(VOLUME)
display.show(ROCKET)

while True:
    if button_b.was_pressed():
        for number in range(COUNT_FROM, 0, -1):
            display.show(number)
            music.pitch(440, TICK_MS)
            sleep(1000 - TICK_MS)
        # Lift-off: at each step the rocket moves up one row and the tone rises by 100 Hz.
        for step in range(6):
            display.show(ROCKET.shift_up(step))
            music.pitch(300 + step * 100, STEP_MS)
        sleep(1000)
        display.show(ROCKET)
    sleep(LOOP_MS)
