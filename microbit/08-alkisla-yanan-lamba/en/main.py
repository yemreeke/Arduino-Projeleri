# ─────────────────────────────────────────
#   BlueGrays · bluegrays.com
#   micro:bit Clap Lamp
# ─────────────────────────────────────────
# Clap once and the whole LED display lights up like a lamp. One more clap
# turns it off. The microphone on the board hears the sound. No extra
# parts are needed.
#
# Pins:
#   LED -> Onboard 5x5 LED display
#   MIC -> Onboard microphone

from microbit import *

# ============ SETTINGS ============
CLAP_LEVEL = 150     # Sound level that counts as a clap, 0-255
LOOP_MS = 50         # Loop pause (ms)

LAMP = Image("99999:99999:99999:99999:99999")

microphone.set_threshold(SoundEvent.LOUD, CLAP_LEVEL)
lamp_on = False

while True:
    # If a loud sound was heard since the last check, flip the lamp's state.
    if microphone.was_event(SoundEvent.LOUD):
        lamp_on = not lamp_on
        if lamp_on:
            display.show(LAMP)
        else:
            display.clear()
    sleep(LOOP_MS)
