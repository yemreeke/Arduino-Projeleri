# ─────────────────────────────────────────
#   BlueGrays · bluegrays.com
#   Raspberry Pi Pico Button Debounce: IRQ vs Software Polling (GP5 + GP4)
# ─────────────────────────────────────────
# The same button is counted two ways and printed side by side on the
# serial monitor: raw polling (catches bounce, over-counts) and IRQ +
# software debounce (accurate). The LED toggles on every accurate press.
#
# Pins:
#   GP4 -> Button (other leg to GND)
#   GP5 -> Green LED (with a 220 ohm resistor)

from machine import Pin
import time

# ============ PINS ============
button = Pin(4, Pin.IN, Pin.PULL_UP)   # Reads 0 when pressed
led    = Pin(5, Pin.OUT)

# ============ COUNTERS ============
raw_count = 0        # Raw polling, over-counts
debounce_count = 0   # IRQ + debounce, accurate count
last_edge = 0        # Last edge time (press or release)
DEBOUNCE_MS = 50     # Steady HIGH time before a press (ms)

# ============ IRQ HANDLER (ISR) ============
def button_handler(pin):
    global debounce_count, last_edge
    now = time.ticks_ms()
    # Has DEBOUNCE_MS passed since the previous edge? (the pin was steady that long)
    steady = time.ticks_diff(now, last_edge) > DEBOUNCE_MS
    last_edge = now   # On every edge, bounces too
    # Falling edge (pin 0) after a steady HIGH: a real press
    if pin.value() == 0 and steady:
        debounce_count += 1
        led.toggle()

# ============ IRQ REGISTRATION ============
# Both edges are watched: press (1 -> 0) and release (0 -> 1)
button.irq(trigger=Pin.IRQ_FALLING | Pin.IRQ_RISING, handler=button_handler)

print("BlueGrays - Button Debounce Comparison")
print("Press the button 10 times and see the difference between the RAW and IRQ counts")

# ============ MAIN LOOP ============
# Raw polling counter (catches bounce, over-counts)
last_raw = 1
while True:
    cur = button.value()
    if last_raw == 1 and cur == 0:
        raw_count += 1
        print("[RAW]:", raw_count, " | [IRQ]:", debounce_count)
    last_raw = cur
    time.sleep_ms(1)   # Fast polling catches bounce
