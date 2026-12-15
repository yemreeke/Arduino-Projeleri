# ─────────────────────────────────────────
#   BlueGrays · bluegrays.com
#   Raspberry Pi Pico Parking Sensor (HC-SR04 + 3 LEDs + Buzzer)
# ─────────────────────────────────────────
# Car parking sensor. The HC-SR04 measures the distance to an obstacle; as
# it gets closer the green, yellow and red LEDs light up in turn and the
# beeps speed up. Very close, the tone becomes continuous and the red LED
# flashes.
#
# Pins:
#   GP27 -> HC-SR04 TRIG
#   GP26 -> HC-SR04 ECHO (1k + 2k divider on real hardware)
#   VBUS -> HC-SR04 VCC (5V), GND.6 -> HC-SR04 GND
#   GP4  -> 220 ohm -> Red LED (cathode to GND)
#   GP8  -> 220 ohm -> Yellow LED (cathode to GND)
#   GP12 -> 220 ohm -> Green LED (cathode to GND)
#   GP17 -> Buzzer (+), other leg to GND

from machine import Pin, PWM, time_pulse_us
import time

# ============ SETTINGS ============
GREEN_CM = 100         # Green on, beeping starts
YELLOW_CM = 50         # Yellow joins in
RED_CM = 25            # Red joins in
STOP_CM = 10           # Continuous tone + flashing red

BEEP_MS = 60           # Length of one beep
SLOW_GAP_MS = 700      # Gap between beeps at GREEN_CM
FAST_GAP_MS = 50       # Gap between beeps near STOP_CM
VOLUME = 32768         # PWM duty, 32768 = 50%
FLASH_MS = 120         # Red flash period in STOP zone

MEASURE_MS = 60        # Measure interval, min 60 ms
PRINT_MS = 250         # Serial print interval
ECHO_TIMEOUT_US = 12000  # beyond ~2 m = no obstacle
SOUND_CM_PER_US = 0.0343  # Speed of sound (20 C)
LOOP_MS = 5            # Main loop step

# Zones from near to far: (name, upper limit cm, (green, yellow, red), tone Hz)
ZONES = (
    ("STOP", STOP_CM, (1, 1, 1), 1900),
    ("RED", RED_CM, (1, 1, 1), 1900),
    ("YELLOW", YELLOW_CM, (1, 1, 0), 1500),
    ("GREEN", GREEN_CM, (1, 0, 0), 1200),
)
CLEAR = len(ZONES)     # No obstacle zone
STOP = 0               # Index of the STOP zone

# ============ HARDWARE ============
trig = Pin(27, Pin.OUT, value=0)
echo = Pin(26, Pin.IN)
led_green = Pin(12, Pin.OUT, value=0)
led_yellow = Pin(8, Pin.OUT, value=0)
led_red = Pin(4, Pin.OUT, value=0)
buzzer = PWM(Pin(17))
buzzer.duty_u16(0)


# ============ MEASUREMENT ============
def measure_cm():
    # Send a 10 us TRIG pulse, time how long ECHO stays HIGH
    trig.value(0)
    time.sleep_us(2)
    trig.value(1)
    time.sleep_us(10)
    trig.value(0)
    pulse = time_pulse_us(echo, 1, ECHO_TIMEOUT_US)
    if pulse < 0:
        return None    # No echo or too far
    # Sound travels there and back: half
    return pulse * SOUND_CM_PER_US / 2


def median3(values):
    # Median of the last 3 readings: one bad reading does not flicker the LEDs
    a, b, c = values
    return max(min(a, b), min(max(a, b), c))


def zone_of(dist):
    if dist is None:
        return CLEAR
    for i, zone in enumerate(ZONES):
        if dist <= zone[1]:
            return i
    return CLEAR


def beep_gap_ms(dist):
    # Between STOP_CM and GREEN_CM the beep gap grows linearly from FAST to SLOW
    ratio = (dist - STOP_CM) / (GREEN_CM - STOP_CM)
    ratio = min(1.0, max(0.0, ratio))
    return int(FAST_GAP_MS + ratio * (SLOW_GAP_MS - FAST_GAP_MS))


# ============ SOUND ============
tone_on = False
tone_hz = 0


def tone(hz):
    # Leave PWM alone if the tone is already on
    global tone_on, tone_hz
    if tone_on and tone_hz == hz:
        return
    buzzer.freq(hz)
    buzzer.duty_u16(VOLUME)
    tone_on = True
    tone_hz = hz


def silence():
    global tone_on
    if tone_on:
        buzzer.duty_u16(0)
        tone_on = False


def set_leds(green, yellow, red):
    led_green.value(green)
    led_yellow.value(yellow)
    led_red.value(red)


def self_test():
    # Short power-on test of LEDs and buzzer: green -> yellow -> red
    for leds, hz in (((1, 0, 0), 1200), ((1, 1, 0), 1500), ((1, 1, 1), 1900)):
        set_leds(*leds)
        tone(hz)
        time.sleep_ms(90)
        silence()
        time.sleep_ms(160)
    set_leds(0, 0, 0)


# ============ MAIN LOOP ============
print("== BlueGrays · bluegrays.com ==")
print("Parking Sensor")
print("LEDs: green <= %d cm, yellow <= %d cm, red <= %d cm, continuous tone <= %d cm"
      % (GREEN_CM, YELLOW_CM, RED_CM, STOP_CM))
print("Beep: starts at %d cm, higher pitch at %d cm and %d cm, continuous at %d cm"
      % (GREEN_CM, YELLOW_CM, RED_CM, STOP_CM))
self_test()

FAR = 999.0                       # Placeholder for no obstacle
history = [FAR, FAR, FAR]         # Last 3 readings
distance = None                   # Filtered distance (cm)
zone = CLEAR
last_zone = -1
now = time.ticks_ms()
next_measure = now
next_print = now
last_beep = time.ticks_add(now, -10000)   # First beep plays at once
beep_end = now

while True:
    now = time.ticks_ms()

    # 1) Measurement: every MEASURE_MS, with a median filter
    if time.ticks_diff(now, next_measure) >= 0:
        next_measure = time.ticks_add(now, MEASURE_MS)
        reading = measure_cm()
        history = history[1:] + [reading if reading is not None else FAR]
        filtered = median3(history)
        distance = None if filtered >= FAR else filtered
        zone = zone_of(distance)
        if zone != last_zone:
            name = "CLEAR" if zone == CLEAR else ZONES[zone][0]
            print("Zone ->", name)
            last_zone = zone

    # 2) LEDs: bar graph, red flashes in the STOP zone
    if zone == CLEAR:
        set_leds(0, 0, 0)
    elif zone == STOP:
        flash_on = (now // FLASH_MS) % 2 == 0
        set_leds(1, 1, 1 if flash_on else 0)
    else:
        set_leds(*ZONES[zone][2])

    # 3) Sound: non-blocking beep timer
    if zone == CLEAR:
        silence()
    elif zone == STOP:
        tone(ZONES[STOP][3])          # Very close: continuous tone
    else:
        if tone_on and time.ticks_diff(now, beep_end) >= 0:
            silence()
        # The gap is recalculated every pass: the next beep speeds up as soon as you get closer
        period = BEEP_MS + beep_gap_ms(distance)
        if not tone_on and time.ticks_diff(now, last_beep) >= period:
            tone(ZONES[zone][3])
            last_beep = now
            beep_end = time.ticks_add(now, BEEP_MS)

    # 4) Serial monitor: distance in cm
    if time.ticks_diff(now, next_print) >= 0:
        next_print = time.ticks_add(now, PRINT_MS)
        if distance is None:
            print("Distance: --- (no obstacle)")
        else:
            print("Distance: %5.1f cm" % distance)

    time.sleep_ms(LOOP_MS)
