# ─────────────────────────────────────────
#   BlueGrays · bluegrays.com
#   micro:bit Mood Badge: Faces with Buttons A and B
# ─────────────────────────────────────────
# Button A shows a happy face, button B a sad one, and both together a
# surprised one. The face stays on; after five seconds without a press the
# board falls asleep. No extra parts are needed.
#
# Pins:
#   LED -> Onboard 5x5 LED display
#   P5 -> Onboard button A
#   P11 -> Onboard button B

from microbit import *

# ============ SETTINGS ============
SLEEP_AFTER_MS = 5000    # Falls asleep after this long (ms)
LOOP_MS = 50             # Loop pause (ms)

last_press = running_time()
display.show(Image.ASLEEP)

while True:
    a = button_a.is_pressed()
    b = button_b.is_pressed()
    if a and b:
        display.show(Image.SURPRISED)
    elif a:
        display.show(Image.HAPPY)
    elif b:
        display.show(Image.SAD)

    # Reset the timer on a press; fall asleep after a long time without one.
    if a or b:
        last_press = running_time()
    elif running_time() - last_press > SLEEP_AFTER_MS:
        display.show(Image.ASLEEP)
    sleep(LOOP_MS)
