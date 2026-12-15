# ─────────────────────────────────────────
#   BlueGrays · bluegrays.com
#   Raspberry Pi Pico 2 Buton ile 2 LED Bağımsız Kontrol (GP12-13 + GP4-5)
# ─────────────────────────────────────────
# Her buton kendi LED'ini bağımsız kontrol eder (push mode)
#
# Pinler:

from machine import Pin
from time import sleep_ms

# ============ LED'LER ============
led_red   = Pin(12, Pin.OUT)    # Kırmızı LED
led_green = Pin(13, Pin.OUT)    # Yeşil LED

# ============ BUTONLAR ============
btn1 = Pin(4, Pin.IN, Pin.PULL_UP)    # Kırmızı kontrol
btn2 = Pin(5, Pin.IN, Pin.PULL_UP)    # Yeşil kontrol

# ============ ANA DÖNGÜ ============
while True:
    # Ternary operator ile tek satırda bağımsız kontrol
    led_red.value(1 if btn1.value() == 0 else 0)
    led_green.value(1 if btn2.value() == 0 else 0)
    sleep_ms(10)
