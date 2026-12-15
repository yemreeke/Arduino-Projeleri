# ─────────────────────────────────────────
#   BlueGrays · bluegrays.com
#   Raspberry Pi Pico Polis Çakar Efekti (Kırmızı + Mavi Strobe, GP11 + GP12)
# ─────────────────────────────────────────
# İki LED sırayla yanar (flip-flop): kırmızı yanarken mavi söner, 0.3 sn
# sonra yer değiştirirler. Hız WAIT_MS ile ayarlanır.
#
# Pinler:
#   GP11 -> Kırmızı LED (220 ohm dirençle)
#   GP12 -> Mavi LED (220 ohm dirençle)
#   LED katotlari -> GND

from machine import Pin
from time import sleep_ms

# ============ PIN / PIN ============
red_led  = Pin(11, Pin.OUT)      # Kırmızı LED
blue_led = Pin(12, Pin.OUT)      # Mavi LED

WAIT_MS = 300      # Renkler arası bekleme (ms)

print("== BlueGrays · bluegrays.com ==")
print("Polis Cakar Basit")
print("Kirmizi: GP11 | Mavi: GP12")

# ============ ANA DÖNGÜ ============
while True:
    # 1) Kırmızı yak, mavi söndür
    red_led.value(1)
    blue_led.value(0)
    print("[FLIP] KIRMIZI")
    sleep_ms(WAIT_MS)

    # 2) Mavi yak, kırmızı söndür
    red_led.value(0)
    blue_led.value(1)
    print("[FLIP] MAVI")
    sleep_ms(WAIT_MS)
