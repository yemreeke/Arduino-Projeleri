# ─────────────────────────────────────────
#   BlueGrays · bluegrays.com
#   Raspberry Pi Pico 3'lü Polis Çakar (3 Burst Flip-Flop, 2 LED GP11 + GP12)
# ─────────────────────────────────────────
# İki LED ile 3'lü patlama: kırmızı 3 kez hızlı yanıp söner, sonra mavi 3
# kez, ve tekrar. #151 ile aynı devre, farklı ritim. BURST_COUNT, FLASH_MS
# ve GAP_MS ile ambulans, itfaiye gibi farklı desenler denenebilir.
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

# ============ AYARLAR ============
BURST_COUNT = 3     # Her renk kaç flaş
FLASH_MS    = 60    # Bir flaş süresi (ms)
GAP_MS      = 200   # Renkler arası ara (ms)

def burst(led, count, duration_ms):
    """
    LED'i 'count' kez hızlı yakıp söndürür
    """
    for _ in range(count):
        led.value(1)
        sleep_ms(duration_ms)
        led.value(0)
        sleep_ms(duration_ms)

print("== BlueGrays · bluegrays.com ==")
print("3'lu Polis Cakar")
print("Kirmizi: GP11 | Mavi: GP12  |  renk basina 3 flas")

# ============ ANA DÖNGÜ ============
while True:
    # 1) Kırmızı 3 kez yanıp söner
    burst(red_led, BURST_COUNT, FLASH_MS)
    print("[BURST] KIRMIZI 3x")
    sleep_ms(GAP_MS)

    # 2) Mavi 3 kez yanıp söner
    burst(blue_led, BURST_COUNT, FLASH_MS)
    print("[BURST] MAVI 3x")
    sleep_ms(GAP_MS)
