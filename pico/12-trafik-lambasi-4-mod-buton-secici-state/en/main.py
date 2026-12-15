# ─────────────────────────────────────────
#   BlueGrays · bluegrays.com
#   Raspberry Pi Pico Traffic Light with 4-Mode Button Selector (State Machine, GP11-13 + GP4)
# ─────────────────────────────────────────
# One button cycles 4 modes: normal cycle (red -> yellow -> green), red
# only, yellow flash and off. Uses a state machine and non-blocking timing
# with time.ticks_ms(), so the button is always responsive.
#
# Pins:
#   GP11 -> Green LED
#   GP12 -> Yellow LED
#   GP13 -> Red LED (each LED with 220 ohm)
#   GP4  -> Button (other leg to GND)

from machine import Pin
import time

# ============ LEDS ============
green  = Pin(11, Pin.OUT)   # Green
yellow = Pin(12, Pin.OUT)   # Yellow
red    = Pin(13, Pin.OUT)   # Red

# ============ BUTTON ============
button = Pin(4, Pin.IN, Pin.PULL_UP)   # Reads 0 when pressed

# ============ STATE ============
# Mode: 0 normal cycle, 1 red only, 2 yellow flash, 3 off
mode = 0
last_btn = 1                 # Previous button value
blink_state = False          # Yellow flash state
last_tick = time.ticks_ms()  # Last flash toggle

# ============ NORMAL CYCLE ============
normal_step = 0                     # 0: red, 1: yellow, 2: green
normal_last = time.ticks_ms()       # Step start time
NORMAL_TIMES = [3000, 1000, 3000]   # Red, Yellow, Green (ms)
LEDS = [red, yellow, green]

def all_off():
    # Turn all LEDs off
    red.off(); yellow.off(); green.off()

# ============ MAIN LOOP ============
while True:
    btn = button.value()

    # ---- Button pressed (1 -> 0): mode change ----
    if last_btn == 1 and btn == 0:
        mode = (mode + 1) % 4
        all_off()
        normal_step = 0
        normal_last = time.ticks_ms()
        time.sleep_ms(200)   # Debounce
    last_btn = btn

    now = time.ticks_ms()

    # ---- Normal traffic light cycle ----
    if mode == 0:
        if time.ticks_diff(now, normal_last) > NORMAL_TIMES[normal_step]:
            normal_step = (normal_step + 1) % 3
            normal_last = now
        all_off()
        LEDS[normal_step].on()

    # ---- Red only (stop) ----
    elif mode == 1:
        all_off(); red.on()

    # ---- Yellow flash, 0.4 s (caution/night) ----
    elif mode == 2:
        if time.ticks_diff(now, last_tick) > 400:
            blink_state = not blink_state
            yellow.value(blink_state)
            last_tick = now
            red.off(); green.off()

    # ---- Off ----
    else:
        all_off()

    time.sleep_ms(10)
