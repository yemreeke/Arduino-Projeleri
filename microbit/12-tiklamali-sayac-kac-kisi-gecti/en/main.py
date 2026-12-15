# ─────────────────────────────────────────
#   BlueGrays · bluegrays.com
#   micro:bit Click Counter: How Many Went By
# ─────────────────────────────────────────
# Button A adds one, button B takes one away and a touch on the gold logo
# resets the counter. The number shows on the LED display; two-digit
# numbers scroll past. Use it to count people at a door or the laps you
# run. No extra parts are needed.
#
# Pins:
#   LED -> Onboard 5x5 LED display
#   P5 -> Onboard button A
#   P11 -> Onboard button B
#   LOGO -> Touch logo

from microbit import *

# ============ SETTINGS ============
LOOP_MS = 50         # Loop pause (ms)


# One digit fits on the display; bigger numbers keep scrolling in the background.
def show_count(number):
    if number < 10:
        display.show(number)
    else:
        display.scroll(number, wait=False, loop=True)


count = 0
show_count(count)

while True:
    # get_presses gives the number of presses since the last check, so no fast press is lost.
    change = button_a.get_presses() - button_b.get_presses()
    if pin_logo.is_touched() and count != 0:
        count = 0
        show_count(count)
    elif change != 0:
        count = max(0, count + change)       # Never goes below zero
        show_count(count)
    sleep(LOOP_MS)
