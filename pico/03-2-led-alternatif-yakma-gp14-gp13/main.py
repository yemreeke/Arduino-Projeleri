# ─────────────────────────────────────────
#   BlueGrays · bluegrays.com
#   Raspberry Pi Pico 2 LED Alternatif Yakma (Blink-Flip Pattern, GP14 + GP13)
# ─────────────────────────────────────────
# İki LED 0.5 sn aralıklarla sırayla yanıp söner (flip-flop): biri
# yanarken diğeri söner. Pin.toggle() ile kod kısa kalır.
#
# Pinler:
#   GP14 -> Kırmızı LED (220 ohm dirençle)
#   GP13 -> Yeşil LED (220 ohm dirençle)
#   LED katotlari -> GND

from machine import Pin
from time import sleep

# ============ PIN / PIN ============
led1 = Pin(14, Pin.OUT)         # Kırmızı LED
led2 = Pin(13, Pin.OUT)         # Yeşil LED

# ============ BAŞLANGIÇ ============
# Biri açık, biri kapalı başlasın
led1.value(1)
led2.value(0)

print("== BlueGrays: 2 LED Alternatif ==")
print("LED1 (Kirmizi): GP14  |  LED2 (Yesil): GP13")

# ============ ANA DÖNGÜ ============
while True:
    # İki LED'i ters çevir
    led1.toggle()
    led2.toggle()
    sleep(0.5)                  # 500 ms bekle
