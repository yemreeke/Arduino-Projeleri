# ─────────────────────────────────────────
#   BlueGrays · bluegrays.com
#   Raspberry Pi Pico PWM LED Fade (Breathing Effect, GP14)
# ─────────────────────────────────────────
# With PWM the LED brightness rises and falls smoothly (breathing effect).
# STEP sets the brightness change per step and STEP_DELAY_MS the wait
# between steps; one breath takes about 1.3 s.
#
# Pins:
#   GP14 -> Green LED (220 ohm resistor, cathode to GND)

from machine import Pin, PWM
from time import sleep_ms

# ============ PWM SETUP ============
led = PWM(Pin(14))
led.freq(1000)          # no visible flicker

STEP          = 512     # Brightness step (0-65535)
STEP_DELAY_MS = 5       # Delay per step (ms)

# ============ MAIN LOOP ============
while True:
    # Fade in (0 -> 65535)
    for duty in range(0, 65536, STEP):
        led.duty_u16(duty)
        sleep_ms(STEP_DELAY_MS)

    # Fade out (65535 -> 0)
    for duty in range(65535, -1, -STEP):
        led.duty_u16(duty)
        sleep_ms(STEP_DELAY_MS)
