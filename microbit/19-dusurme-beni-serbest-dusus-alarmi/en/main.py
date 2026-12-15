# ─────────────────────────────────────────
#   BlueGrays · bluegrays.com
#   micro:bit Don't Drop Me: Freefall Alarm
# ─────────────────────────────────────────
# The board notices when it slips from your hand and starts to fall: a
# surprised face shows and the speaker lets out a rising scream. The
# accelerometer inside the board detects the fall. Drop it onto a pillow
# when you test. No extra parts are needed.
#
# Pins:
#   LED -> Onboard 5x5 LED display
#   ACCEL -> Onboard accelerometer
#   SPEAKER -> Onboard speaker

from microbit import *
import music

# ============ SETTINGS ============
VOLUME = 200         # Volume, 0-255
FACE_MS = 1500       # How long the face stays on (ms)
LOOP_MS = 20         # Loop pause (ms)

set_volume(VOLUME)
display.show(Image.HAPPY)

while True:
    if accelerometer.was_gesture("freefall"):
        display.show(Image.SURPRISED)
        # The scream: the tone climbs quickly from 600 Hz to 1500 Hz.
        for pitch in range(600, 1600, 100):
            music.pitch(pitch, 40)
        sleep(FACE_MS)
        display.show(Image.HAPPY)
    sleep(LOOP_MS)
