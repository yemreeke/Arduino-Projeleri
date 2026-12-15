# ─────────────────────────────────────────
#   BlueGrays · bluegrays.com
#   Raspberry Pi Pico Parking Barrier (SG90 Servo + 2 LEDs + Button + Buzzer)
# ─────────────────────────────────────────
# Pressing the button raises the servo barrier smoothly and lights the
# green LED. It stays open for 3 s, then lowers slowly with warning beeps
# and a flashing red LED. A press while it is lowering raises it again at
# once for safety.
#
# Pins:
#   GP28 -> signal (orange)
#   VBUS -> Servo V+ (red, 5V), GND.8 -> Servo GND (brown)
#   GP4  -> 220 ohm -> Red LED (cathode to GND)
#   GP8  -> 220 ohm -> Green LED (cathode to GND)
#   GP14 -> Button (other leg to GND)
#   GP17 -> Buzzer (+), other leg to GND

from machine import Pin, PWM
import time

# ============ SETTINGS ============
DOWN_ANGLE = 90        # Barrier closed: arm horizontal
UP_ANGLE = 0           # Barrier open: arm upright
OPEN_MOVE_MS = 900     # Raise time (full travel)
CLOSE_MOVE_MS = 3000   # Lower time; slow, with warnings
OPEN_TIME_MS = 3000    # Time the barrier stays open
MIN_US = 544           # Pulse width at 0 degrees
MAX_US = 2400          # Pulse width at 180 degrees

WARN_HZ = 1400         # Warning beep while lowering
WARN_MS = 150          # Warning beep / gap length
TICK_HZ = 1000         # Second tick while open
VOLUME = 32768         # PWM duty, 32768 = 50%
DEBOUNCE_MS = 25       # Button debounce
LOOP_MS = 5            # Main loop step

CLOSED, OPENING, OPEN, CLOSING = 0, 1, 2, 3
STATE_NAMES = ("CLOSED", "RISING", "OPEN", "LOWERING")

# ============ HARDWARE ============
servo = PWM(Pin(28))
servo.freq(50)                    # SG90: 50 Hz, 20 ms period
led_red = Pin(4, Pin.OUT, value=1)
led_green = Pin(8, Pin.OUT, value=0)
button = Pin(14, Pin.IN, Pin.PULL_UP)
buzzer = PWM(Pin(17))
buzzer.duty_u16(0)


# ============ SERVO ============
def write_angle(deg):
    # Convert angle to pulse width: 0 -> MIN_US, 180 -> MAX_US
    us = MIN_US + (MAX_US - MIN_US) * deg / 180
    servo.duty_ns(int(us * 1000))


angle = DOWN_ANGLE       # Current angle
written = -1.0           # Last angle sent to the servo
move_from = DOWN_ANGLE
move_target = DOWN_ANGLE
move_start = 0
move_ms = 1


def move_to(target, full_ms, now):
    # Time scales with the remaining travel: a half-way reversal keeps the same speed
    global move_from, move_target, move_start, move_ms
    move_from = angle
    move_target = target
    move_start = now
    travel = abs(target - angle) / abs(DOWN_ANGLE - UP_ANGLE)
    move_ms = max(1, int(full_ms * travel))


def update_servo(now):
    # Smooth motion (smoothstep): ease in, speed up, ease out. Returns True when done.
    global angle, written
    t = time.ticks_diff(now, move_start) / move_ms
    if t > 1:
        t = 1
    eased = t * t * (3 - 2 * t)
    angle = move_from + (move_target - move_from) * eased
    if abs(angle - written) >= 0.5 or t == 1:
        write_angle(angle)
        written = angle
    return t >= 1


# ============ SOUND ============
signal = []              # Queued signal steps
signal_end = 0
current_hz = 0


def set_tone(hz):
    global current_hz
    if hz == current_hz:
        return
    if hz:
        buzzer.freq(hz)
        buzzer.duty_u16(VOLUME)
    else:
        buzzer.duty_u16(0)
    current_hz = hz


def play(*steps):
    # Non-blocking signal: (Hz, ms) steps play in the main loop; 0 Hz = silence
    global signal, signal_end
    signal = list(steps)
    signal_end = time.ticks_ms()


def update_sound(now):
    global signal_end
    if time.ticks_diff(now, signal_end) < 0:
        return                           # A signal step is playing
    if signal:
        hz, ms = signal.pop(0)
        set_tone(hz)
        signal_end = time.ticks_add(now, ms)
    elif state == CLOSING:
        set_tone(WARN_HZ if warn_phase(now) else 0)
    else:
        set_tone(0)


def warn_phase(now):
    # Beep and red LED share one rhythm
    return (time.ticks_diff(now, move_start) // WARN_MS) % 2 == 0


# ============ BUTTON ============
btn_raw = 1
btn_stable = 1
btn_changed = 0


def button_pressed(now):
    # Debounced; True only on the press edge
    global btn_raw, btn_stable, btn_changed
    raw = button.value()
    if raw != btn_raw:
        btn_raw = raw
        btn_changed = now
    if raw != btn_stable and time.ticks_diff(now, btn_changed) >= DEBOUNCE_MS:
        btn_stable = raw
        return raw == 0
    return False


# ============ STATE MACHINE ============
state = CLOSED
open_until = 0
last_tick = 0
vehicles = 0


def set_state(new_state):
    global state
    state = new_state
    print("State:", STATE_NAMES[state])


def on_button(now):
    global vehicles, open_until, last_tick
    if state == CLOSED:
        vehicles += 1
        print("Vehicle #%d" % vehicles)
        move_to(UP_ANGLE, OPEN_MOVE_MS, now)
        set_state(OPENING)
        play((880, 70), (0, 30), (1175, 90))
    elif state == OPEN:
        # Car still passing: restart the timer
        open_until = time.ticks_add(now, OPEN_TIME_MS)
        last_tick = OPEN_TIME_MS // 1000
        print("Time extended: %d s" % (OPEN_TIME_MS // 1000))
        play((1175, 60))
    elif state == CLOSING:
        # Safety: the lowering barrier rises again at once
        print("Safety! Barrier rising again")
        move_to(UP_ANGLE, OPEN_MOVE_MS, now)
        set_state(OPENING)
        play((1800, 60), (0, 40), (1800, 60), (0, 40), (1800, 60))


def update_state(now):
    global open_until, last_tick
    if state == OPENING:
        if update_servo(now):
            open_until = time.ticks_add(now, OPEN_TIME_MS)
            last_tick = OPEN_TIME_MS // 1000
            set_state(OPEN)
    elif state == OPEN:
        left_ms = time.ticks_diff(open_until, now)
        # A short tick every second: 3, 2, 1
        left_s = (left_ms + 999) // 1000
        if 0 < left_s < last_tick:
            last_tick = left_s
            play((TICK_HZ, 25))
        if left_ms <= 0:
            move_to(DOWN_ANGLE, CLOSE_MOVE_MS, now)
            set_state(CLOSING)
    elif state == CLOSING:
        if update_servo(now):
            set_state(CLOSED)
            print("Vehicles passed: %d" % vehicles)

    # LEDs: green while open, red when closed, red flashes while lowering
    led_green.value(1 if state in (OPENING, OPEN) else 0)
    if state == CLOSING:
        led_red.value(1 if warn_phase(now) else 0)
    else:
        led_red.value(1 if state == CLOSED else 0)


# ============ MAIN LOOP ============
print("== BlueGrays · bluegrays.com ==")
print("Pico Parking Barrier")
print("Press the button: the barrier rises and lowers after %d s" % (OPEN_TIME_MS // 1000))
print("Press again while open to restart the %d s timer" % (OPEN_TIME_MS // 1000))
write_angle(DOWN_ANGLE)          # Barrier closed at start
written = DOWN_ANGLE
play((880, 100))
print("State:", STATE_NAMES[state])

while True:
    now = time.ticks_ms()
    if button_pressed(now):
        on_button(now)
    update_state(now)
    update_sound(now)
    time.sleep_ms(LOOP_MS)
