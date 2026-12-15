# ─────────────────────────────────────────
#   BlueGrays · bluegrays.com
#   micro:bit Firefly Jar: More Lights in the Dark
# ─────────────────────────────────────────
# Fireflies glow up slowly at random places on the display and fade away
# again. The LED display also measures the light around it: the darker the
# room, the more fireflies glow at the same time. No extra parts are
# needed.
#
# Pins:
#   LED -> Onboard 5x5 LED display, also senses light

from microbit import *
import random

# ============ SETTINGS ============
MAX_FLIES = 6        # Most fireflies at once, in full darkness
FRAME_MS = 80        # Time for one animation frame (ms)
LIGHT_EVERY = 10     # Measure the light every this many frames

flies = []           # Each firefly: [x, y, brightness, step]
target = 1
frame = 0

while True:
    # The darker it is, the bigger the target: 6 at a level of 0, 1 at 214 and above.
    if frame % LIGHT_EVERY == 0:
        light = display.read_light_level()
        target = MAX_FLIES - MAX_FLIES * light // 256
    if len(flies) < target and random.randint(0, 3) == 0:
        x, y = random.randint(0, 4), random.randint(0, 4)
        if all(f[0] != x or f[1] != y for f in flies):
            flies.append([x, y, 0, 1])
    # Each firefly gets one step brighter every frame; at 9 it fades at the same speed.
    img = Image(5, 5)
    for f in flies:
        f[2] += f[3]
        if f[2] == 9:
            f[3] = -1
        img.set_pixel(f[0], f[1], f[2])
    flies = [f for f in flies if f[2] > 0]
    display.show(img)
    frame += 1
    sleep(FRAME_MS)
