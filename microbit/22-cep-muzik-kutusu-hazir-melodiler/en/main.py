# ─────────────────────────────────────────
#   BlueGrays · bluegrays.com
#   micro:bit Pocket Music Box: Built-in Tunes
# ─────────────────────────────────────────
# Button B moves to the next tune and A to the one before; every tune has
# its own icon on the display. Touch the gold logo and the chosen tune
# plays on the speaker. No extra parts are needed.
#
# Pins:
#   LED -> Onboard 5x5 LED display
#   P5 -> Onboard button A
#   P11 -> Onboard button B
#   LOGO -> Touch logo
#   SPEAKER -> Onboard speaker

from microbit import *
import music

# ============ SETTINGS ============
LOOP_MS = 50         # Loop pause (ms)

# Each row is a tune and its icon: first the built-in tune, then the image shown while choosing.
TUNES = [
    (music.BIRTHDAY, Image.HEART),
    (music.ENTERTAINER, Image.HAPPY),
    (music.RINGTONE, Image.MUSIC_QUAVER),
    (music.FUNK, Image.DUCK),
    (music.DADADADUM, Image.SURPRISED),
]

choice = 0
display.show(TUNES[choice][1])

while True:
    # % wraps from the end of the list to the start and from the start to the end.
    if button_b.was_pressed():
        choice = (choice + 1) % len(TUNES)
        display.show(TUNES[choice][1])
    if button_a.was_pressed():
        choice = (choice - 1) % len(TUNES)
        display.show(TUNES[choice][1])
    if pin_logo.is_touched():
        music.play(TUNES[choice][0])
    sleep(LOOP_MS)
