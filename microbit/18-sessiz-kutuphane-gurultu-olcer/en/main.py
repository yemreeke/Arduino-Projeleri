# ─────────────────────────────────────────
#   BlueGrays · bluegrays.com
#   micro:bit Quiet Library: Noise Meter
# ─────────────────────────────────────────
# The microphone measures the sound around it and the display draws the
# last five readings as a bar chart: the louder it gets, the taller the
# bars. When the sound goes over the limit an angry face appears. No extra
# parts are needed.
#
# Pins:
#   LED -> Onboard 5x5 LED display
#   MIC -> Onboard microphone

from microbit import *

# ============ SETTINGS ============
LIMIT = 160          # Above this counts as noise, 0-255
STEP = 40            # Sound level for one LED
FACE_MS = 1000       # How long the face stays on (ms)
SAMPLE_MS = 200      # Wait between readings (ms)

levels = [0, 0, 0, 0, 0]

while True:
    level = microphone.sound_level()
    if level > LIMIT:
        display.show(Image.ANGRY)
        sleep(FACE_MS)
    # Drop the oldest reading and add the new one at the end: the chart moves left.
    levels = levels[1:] + [level]
    for x in range(5):
        height = min(5, levels[x] // STEP)
        for y in range(5):
            display.set_pixel(x, 4 - y, 9 if y < height else 0)
    sleep(SAMPLE_MS)
