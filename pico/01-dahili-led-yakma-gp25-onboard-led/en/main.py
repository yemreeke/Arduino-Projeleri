# ─────────────────────────────────────────
#   BlueGrays · bluegrays.com
#   Raspberry Pi Pico Onboard LED Blink (Pico and Pico W)
# ─────────────────────────────────────────
# Blinks the onboard LED of the Pico every 0.5 s; the classic "Hello
# World" project. No external parts, just the Pico and a USB cable. The
# code works on both the Pico and the Pico W.
#
# Pins:
#   LED  -> Onboard LED (on the board)

from machine import Pin
import time

# ============ PIN / PIN ============
# The name "LED" instead of a pin number: it finds the onboard LED on both the Pico and the Pico W
# (on the Pico W this LED is wired to the Wi-Fi chip, not a GP pin).
LED_PIN = "LED"                 # Onboard LED
led = Pin(LED_PIN, Pin.OUT)

print("== BlueGrays: Pico Onboard LED Blink ==")
print("LED pin: LED (Pico / Pico W)")
print("LED toggles every 500ms")

# ============ MAIN LOOP ============
while True:
    led.on()                    # Turn the LED on
    print("[LED] ON")
    time.sleep(0.5)

    led.off()                   # Turn the LED off
    print("[LED] OFF")
    time.sleep(0.5)
