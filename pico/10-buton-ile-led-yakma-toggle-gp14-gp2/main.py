# ─────────────────────────────────────────
#   BlueGrays · bluegrays.com
#   Raspberry Pi Pico Buton ile LED Yakma (Toggle, GP14 + GP2)
# ─────────────────────────────────────────
# Butona her basışta LED durum değiştirir (toggle modu): bas yansın,
# tekrar bas sönsün. Buton bırakılana kadar beklenir, 50 ms debounce
# yanlış tetiklemeyi önler.
#
# Pinler:
#   GP14 -> Kırmızı LED (220 ohm dirençle)
#   GP2  -> Buton (diğer ucu GND)

from machine import Pin
from time import sleep_ms

led    = Pin(14, Pin.OUT)
button = Pin(2, Pin.IN, Pin.PULL_UP)   # PULL_UP: basılınca 0

while True:
    # 1. Butonun basılmasını bekle
    while button.value() == 1:
        sleep_ms(10)

    # 2. Basıldı: LED'i ters çevir
    led.toggle()
    sleep_ms(50)   # Basış zıplamasını atla

    # 3. Butonun bırakılmasını bekle
    while button.value() == 0:
        sleep_ms(10)

    # 4. Zıplama sonrası bekleme
    sleep_ms(50)
