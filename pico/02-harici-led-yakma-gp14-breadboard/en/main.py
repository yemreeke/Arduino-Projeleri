# ─────────────────────────────────────────
#   BlueGrays · bluegrays.com
#   Raspberry Pi Pico: Controlling an External LED (GP14 + Breadboard)
# ─────────────────────────────────────────
# An external LED on a breadboard blinks every 0.5 s. Shows how to use any
# Pico GPIO pin as an output.
#
# Pins:
#   GP14 -> 220 ohm resistor -> LED (+, long leg)
#   Red LED (-, short leg) -> GND

from machine import Pin
import time

# ============ PIN / PIN ============
LED_PIN = 14                    # Any free GPIO
led = Pin(LED_PIN, Pin.OUT)

print("== BlueGrays: Pico External LED Blink ==")
print("LED pin: GP" + str(LED_PIN))
print("500ms on 500ms off")

# ============ MAIN LOOP ============
while True:
    led.on()                    # Turn the LED on
    print("[LED] ON")
    time.sleep(0.5)

    led.off()                   # Turn the LED off
    print("[LED] OFF")
    time.sleep(0.5)
