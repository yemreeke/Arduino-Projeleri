# ─────────────────────────────────────────
#   BlueGrays · bluegrays.com
#   Raspberry Pi Pico Binary Clock (6 LEDs + Button)
# ─────────────────────────────────────────
# A clock that shows the time as binary numbers. The 6 LEDs are the
# 32-16-8-4-2-1 places; the lit LEDs add up to the value. A short press
# switches between seconds, minutes and hours; a long press sets the
# field. Every full hour a light sweep runs, and the onboard LED ticks the
# seconds.
#
# Pins:
#   GP2  -> LED 1 (bit 0), through 220 ohm
#   GP3  -> LED 2 (bit 1), through 220 ohm
#   GP4  -> LED 4 (bit 2), through 220 ohm
#   GP5  -> LED 8 (bit 3), through 220 ohm
#   GP6  -> LED 16 (bit 4), through 220 ohm
#   GP7  -> LED 32 (bit 5), through 220 ohm
#   GP15 -> Button (other leg to GND)
#   LED  -> Onboard LED (seconds tick)
#   GND  -> LED cathodes, button

from machine import Pin
import time

# ============ SETTINGS ============
START_TIME = (12, 59, 50)  # Start time (h, m, s)
SEC, MIN, HOUR = range(3)
START_MODE = SEC       # Field shown at start
LONG_MS = 800          # Long press time
DEBOUNCE_MS = 20       # Button debounce time
MODE_MS = 500          # How long the mode marker shows
BLINK_MS = 300         # Blink period in set mode
SET_TIMEOUT_MS = 10000 # Set mode saves after this idle time
SWEEP_STEP_MS = 60     # Step of the full hour sweep
SWEEP_ROUNDS = 2       # Number of sweeps
TICK_MS = 100          # Onboard LED flash length
LOOP_MS = 5            # Loop step

# In order bit 0 (1) ... bit 5 (32)
LED_PINS = (2, 3, 4, 5, 6, 7)
MODE_NAMES = ("SECONDS", "MINUTES", "HOURS")
# Mode marker: 1, 2 or 3 LEDs from the left (seconds, minutes, hours)
MODE_MARKS = (0b100000, 0b110000, 0b111000)


# ============ HARDWARE ============
leds = [Pin(gp, Pin.OUT, value=0) for gp in LED_PINS]
# The name "LED" finds the onboard LED on both the Pico and the Pico W (not a GP pin on the W)
tick_led = Pin("LED", Pin.OUT, value=0)   # The Pico's onboard LED


class Button:
    # Pull-up button: reads 0 when pressed. update() 1 = pressed, -1 = released
    def __init__(self, gp):
        self.pin = Pin(gp, Pin.IN, Pin.PULL_UP)
        self.down = False
        self.changed_at = time.ticks_ms()

    def update(self, now):
        pressed = self.pin.value() == 0
        if pressed != self.down and time.ticks_diff(now, self.changed_at) >= DEBOUNCE_MS:
            self.down = pressed
            self.changed_at = now
            return 1 if pressed else -1
        return 0

    def held_ms(self, now):
        return time.ticks_diff(now, self.changed_at)


button = Button(15)
shown = -1                 # Last pattern on the LEDs


def show_bits(pattern):
    # If the pattern changed, write the 6 LEDs: bit i -> LED i
    global shown
    if pattern == shown:
        return
    shown = pattern
    for i, led in enumerate(leds):
        led.value((pattern >> i) & 1)


def binary(v):
    # 6 digit binary text, e.g. 13 -> 001101
    return "".join("1" if v >> i & 1 else "0" for i in range(5, -1, -1))


# ============ CLOCK ============
clock_s = (START_TIME[0] * 3600 + START_TIME[1] * 60 + START_TIME[2]) % 86400
start = time.ticks_ms()
next_second = time.ticks_add(start, 1000)
tick_off_at = start


def hms():
    return clock_s // 3600, clock_s // 60 % 60, clock_s % 60


def field_value(m):
    h, mi, s = hms()
    return (s, mi, h)[m]


def time_text():
    return "%02d:%02d:%02d" % hms()


# ============ STATE ============
mode = START_MODE
setting = False            # Set mode
long_done = False          # Long press handled for this press
marker_until = start       # When the mode marker ends
sweep_at = None            # Start of the light sweep
blink_ref = start          # Start of the blink cycle
last_press = start         # Last press in set mode


def report(prefix):
    v = field_value(mode)
    print("%s %s: %d = %s  (%s)" % (prefix, MODE_NAMES[mode], v, binary(v), time_text()))


def save_setting(now):
    global setting
    setting = False
    print("Time set: %s" % time_text())


def on_short(now):
    global mode, marker_until, clock_s, blink_ref, last_press
    if setting:
        # In set mode every short press adds 1 to the selected field
        h, mi, s = hms()
        if mode == HOUR:
            h = (h + 1) % 24
        else:
            mi = (mi + 1) % 60
        clock_s = h * 3600 + mi * 60 + s
        blink_ref = now
        last_press = now
        report("+1")
    else:
        mode = (mode + 1) % 3
        marker_until = time.ticks_add(now, MODE_MS)
        report("Mode")


def on_long(now):
    global setting, clock_s, next_second, blink_ref, last_press
    if setting:
        if mode == MIN:
            # After setting the minutes, the seconds restart from zero
            clock_s -= clock_s % 60
            next_second = time.ticks_add(now, 1000)
        save_setting(now)
    elif mode == SEC:
        # In seconds mode a long press zeroes the seconds (sync to a time signal)
        clock_s -= clock_s % 60
        next_second = time.ticks_add(now, 1000)
        print("Seconds zeroed: %s" % time_text())
    else:
        setting = True
        blink_ref = now
        last_press = now
        report("Set")


def frame(now):
    # The LED pattern right now: sweep > mode marker > set (blinking) > value
    if sweep_at is not None:
        step = time.ticks_diff(now, sweep_at) // SWEEP_STEP_MS
        pos = step % 10
        return 1 << (pos if pos < 6 else 10 - pos)     # back and forth
    if time.ticks_diff(marker_until, now) > 0:
        return MODE_MARKS[mode]
    if setting and time.ticks_diff(now, blink_ref) // BLINK_MS % 2:
        return 0
    return field_value(mode)


# ============ MAIN LOOP ============
print("== BlueGrays · bluegrays.com ==")
print("Pico Binary Clock")
print("Short press: next field, long: set")
print("LEDs: 32 16 8 4 2 1")
report("Mode")

next_loop = time.ticks_ms()
while True:
    now = time.ticks_ms()

    # Second counter: each next second is added to the last one, so it never drifts
    if time.ticks_diff(now, next_second) >= 0:
        next_second = time.ticks_add(next_second, 1000)
        clock_s = (clock_s + 1) % 86400
        tick_led.value(1)
        tick_off_at = time.ticks_add(now, TICK_MS)
        if clock_s % 60 == 0:
            print("Time %s" % time_text()[:5])
        if clock_s % 3600 == 0 and not setting:
            sweep_at = now                 # Full hour: light sweep
    if not setting and time.ticks_diff(now, tick_off_at) >= 0:
        tick_led.value(0)
    if sweep_at is not None and time.ticks_diff(now, sweep_at) >= SWEEP_STEP_MS * 10 * SWEEP_ROUNDS:
        sweep_at = None

    # Button: a short press acts on release, a long press as soon as LONG_MS passes
    b = button.update(now)
    if b == 1:
        long_done = False
        sweep_at = None                    # A press stops the sweep
    elif button.down and not long_done and button.held_ms(now) >= LONG_MS:
        long_done = True
        on_long(now)
    elif b == -1 and not long_done:
        on_short(now)

    if setting:
        tick_led.value(1)          # Onboard LED on while setting
        if time.ticks_diff(now, last_press) >= SET_TIMEOUT_MS:
            save_setting(now)

    show_bits(frame(now))

    # Fixed step: wait until the next 5 ms
    next_loop = time.ticks_add(next_loop, LOOP_MS)
    wait = time.ticks_diff(next_loop, time.ticks_ms())
    if wait > 0:
        time.sleep_ms(wait)
    else:
        next_loop = time.ticks_ms()
