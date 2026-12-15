# ─────────────────────────────────────────
#   BlueGrays · bluegrays.com
#   Raspberry Pi Pico Alternating Two LEDs (Blink-Flip Pattern, GP14 + GP13)
# ─────────────────────────────────────────
# Two LEDs blink alternately every 0.5 s (flip-flop): one is on while the
# other is off. Pin.toggle() keeps the code short.
#
# Pins:
#   GP14 -> Red LED (with a 220 ohm resistor)
#   GP13 -> Green LED (with a 220 ohm resistor)
#   LED katotlari -> LED cathodes -> GND

from machine import Pin
from time import sleep

# ============ PIN / PIN ============
led1 = Pin(14, Pin.OUT)         # Red LED
led2 = Pin(13, Pin.OUT)         # Green LED

# ============ INIT ============
# Start with opposite states
led1.value(1)
led2.value(0)

print("== BlueGrays: 2 LED Alternating ==")
print("LED1 (Red): GP14  |  LED2 (Green): GP13")

# ============ MAIN LOOP ============
while True:
    # Toggle both LEDs
    led1.toggle()
    led2.toggle()
    sleep(0.5)                  # 500 ms delay
