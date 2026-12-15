# ─────────────────────────────────────────
#   BlueGrays · bluegrays.com
#   Raspberry Pi Pico Buton ile LED Yakma (Push, GP14 + GP2)
# ─────────────────────────────────────────
# Butona basılı tutuldukça LED yanar, bırakılınca söner (push modu). Buton
# dahili PULL_UP ile okunur: basılıyken 0, bırakılınca 1.
#
# Pinler:
#   GP14 -> Kırmızı LED (220 ohm dirençle)
#   GP2  -> Buton (diğer ucu GND)

from machine import Pin
from time import sleep_ms

# ============ PIN / PIN ============
led    = Pin(14, Pin.OUT)
button = Pin(2, Pin.IN, Pin.PULL_UP)   # PULL_UP: basılınca 0

# ============ ANA DÖNGÜ ============
while True:
    if button.value() == 0:      # Basılı
        led.value(1)
    else:                        # Bırakıldı
        led.value(0)
    sleep_ms(10)
