# ─────────────────────────────────────────
#   BlueGrays · bluegrays.com
#   micro:bit Blow Out the Candle: A Flame the Microphone Puts Out
# ─────────────────────────────────────────
# A candle with a flickering flame burns on the display. Blow toward the
# microphone: the flame goes out and only the candle is left. Touch the
# gold logo and it lights again. No extra parts are needed.
#
# Pins:
#   LED -> Onboard 5x5 LED display
#   MIC -> Onboard microphone
#   LOGO -> Touch logo

from microbit import *
import random

# ============ SETTINGS ============
BLOW_LEVEL = 120     # Above this counts as a blow, 0-255
FLICKER_MS = 120     # How often the flame changes (ms)

# Three shapes of the flame: upright, leaning right and leaning left. The digits are the LED
# brightness (0-9).
FLAMES = [
    Image("00900:09790:09590:00900:09990"),
    Image("00090:00970:09590:00900:09990"),
    Image("09000:07900:09590:00900:09990"),
]
CANDLE = Image("00000:00000:00000:00900:09990")

lit = True

while True:
    if lit:
        display.show(random.choice(FLAMES))
        if microphone.sound_level() > BLOW_LEVEL:
            lit = False
            display.show(CANDLE)
    elif pin_logo.is_touched():
        lit = True
    sleep(FLICKER_MS)
