# ─────────────────────────────────────────
#   BlueGrays · bluegrays.com
#   Raspberry Pi Pico Karaşimşek / Knight Rider (6 LED Git-Gel, GP9 ↔ GP14)
# ─────────────────────────────────────────
# 6 LED GP9'dan GP14'e gider, sonra GP14'ten GP9'a geri döner; klasik
# "Karaşimşek" (Knight Rider) tarayıcı efekti. #153 ile aynı devre, farklı
# kod. Hız WAIT_MS ile ayarlanır.
#
# Pinler:
#   GP9, GP10, GP11, GP12, GP13, GP14 -> 6 kırmızı LED (sırayla)
#   Her LED 220 ohm dirençle, katotlar GND'ye

from machine import Pin
from time import sleep_ms

# ============ PIN / PIN ============
LED_PINS = [9, 10, 11, 12, 13, 14]               # İleri yön sırası
leds = [Pin(p, Pin.OUT) for p in LED_PINS]       # Hepsi çıkış

WAIT_MS = 100      # Her LED arası bekleme (ms)

# ============ YARDIMCI ============
def all_off():
    # Tüm LED'leri söndür
    for led in leds:
        led.value(0)

# ============ ANA DÖNGÜ ============
while True:
    # 1) İleri: GP9'dan GP14'e
    for led in leds:
        all_off()
        led.value(1)
        sleep_ms(WAIT_MS)

    # 2) Geri: GP14'ten GP9'a (ters liste)
    for led in reversed(leds):
        all_off()
        led.value(1)
        sleep_ms(WAIT_MS)
