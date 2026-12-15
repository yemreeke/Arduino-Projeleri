# ─────────────────────────────────────────
#   BlueGrays · bluegrays.com
#   Raspberry Pi Pico Yürüyen LED / Chasing LED (6 LED, GP14 → GP9)
# ─────────────────────────────────────────
# 6 LED GP14'ten GP9'a doğru sırayla tek tek yanar ("yürüyen ışık"
# animasyonu). Hız WAIT_MS ile ayarlanır: 50 ms hızlı, 500 ms yavaş.
#
# Pinler:
#   GP14, GP13, GP12, GP11, GP10, GP9 -> 6 kırmızı LED (sırayla)
#   Her LED 220 ohm dirençle, katotlar GND'ye

from machine import Pin
from time import sleep_ms

# ============ PIN / PIN ============
LED_PINS = [14, 13, 12, 11, 10, 9]               # Yanma sırası
leds = [Pin(p, Pin.OUT) for p in LED_PINS]       # Hepsi çıkış

WAIT_MS = 120      # Her LED arası bekleme (ms)

# ============ YARDIMCI ============
def all_off():
    # Tüm LED'leri söndür
    for led in leds:
        led.value(0)

# ============ ANA DÖNGÜ ============
while True:
    # Her adımda yalnız bir LED yanar
    for led in leds:
        all_off()
        led.value(1)
        sleep_ms(WAIT_MS)
