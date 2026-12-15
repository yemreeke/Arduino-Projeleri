# ─────────────────────────────────────────
#   BlueGrays · bluegrays.com
#   micro:bit Spirit Level: A Dot That Slides as You Tilt
# ─────────────────────────────────────────
# Tilt the board and the lit dot slides toward the lower edge like a
# marble. When the dot sits right in the middle the board is level. The
# accelerometer inside the board measures the tilt. No extra parts are
# needed.
#
# Pins:
#   LED -> Onboard 5x5 LED display
#   ACCEL -> Onboard accelerometer

from microbit import *

# ============ SETTINGS ============
TILT_MAX = 400       # At this tilt the dot reaches the edge
LOOP_MS = 50         # Loop pause (ms)


# Turns a tilt value (from -TILT_MAX to TILT_MAX) into an LED position from 0 to 4.
def to_led(tilt):
    position = (tilt + TILT_MAX) * 5 // (2 * TILT_MAX)
    return max(0, min(4, position))


while True:
    x = to_led(accelerometer.get_x())        # Left-right tilt
    y = to_led(accelerometer.get_y())        # Front-back tilt
    display.clear()
    display.set_pixel(x, y, 9)
    sleep(LOOP_MS)
