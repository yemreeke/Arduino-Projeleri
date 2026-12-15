# ─────────────────────────────────────────
#   BlueGrays · bluegrays.com
#   Raspberry Pi Pico Harici LED Yakma (GP14 + Breadboard)
# ─────────────────────────────────────────
# Breadboard'a harici LED bağlanır ve 0.5 sn aralıklarla yakılıp
# söndürülür. Pico'nun herhangi bir GPIO pininin çıkış olarak nasıl
# kullanıldığını gösterir.
#
# Pinler:
#   GP14 -> 220 ohm direnç -> LED (+, uzun bacak)
#   Kırmızı LED (-, kısa bacak) -> GND

from machine import Pin
import time

# ============ PIN / PIN ============
LED_PIN = 14                    # Herhangi bir boş GPIO
led = Pin(LED_PIN, Pin.OUT)

print("== BlueGrays: Pico Harici LED Blink ==")
print("LED pin: GP" + str(LED_PIN))
print("500ms yakip 500ms sonduruyor")

# ============ ANA DÖNGÜ ============
while True:
    led.on()                    # LED'i yak
    print("[LED] ACIK")
    time.sleep(0.5)

    led.off()                   # LED'i söndür
    print("[LED] KAPALI")
    time.sleep(0.5)
