# ─────────────────────────────────────────
#   BlueGrays · bluegrays.com
#   micro:bit Pocket Doorbell: Ding Dong
# ─────────────────────────────────────────
# Press button A and the onboard speaker plays a two-note doorbell. Button
# B plays one of the built-in tunes. A note shows while it plays and a
# house while it waits. No extra parts are needed.
#
# Pins:
#   LED -> Onboard 5x5 LED display
#   P5 -> Onboard button A
#   P11 -> Onboard button B
#   SPEAKER -> Onboard speaker

from microbit import *
import music

# ============ SETTINGS ============
VOLUME = 150         # Volume, 0-255
LOOP_MS = 50         # Loop pause (ms)

# How a note is written: the letter is the note, the number the octave, and the number after the
# colon the length.
DING_DONG = ["e5:4", "c5:8"]

set_volume(VOLUME)
display.show(Image.HOUSE)

while True:
    if button_a.was_pressed():
        display.show(Image.MUSIC_QUAVERS)
        music.play(DING_DONG)
        display.show(Image.HOUSE)
    elif button_b.was_pressed():
        display.show(Image.MUSIC_CROTCHET)
        music.play(music.POWER_UP)           # Built-in tune
        display.show(Image.HOUSE)
    sleep(LOOP_MS)
