# ─────────────────────────────────────────
#   BlueGrays · bluegrays.com
#   Raspberry Pi Pico Trafik Lambası (3 LED Sıralı, GP11/GP12/GP13)
# ─────────────────────────────────────────
# Kırmızı, sarı ve yeşil LED'lerle gerçek trafik ışığı döngüsü: yeşil 4
# sn, sarı 1.5 sn, kırmızı 3 sn, sonra kırmızı + sarı 1 sn (Avrupa tipi
# kalkış). Tüm LED'leri söndüren yardımcı fonksiyon ile kod tekrarı
# önlenir.
#
# Pinler:
#   GP11 -> Yeşil LED
#   GP12 -> Sarı LED
#   GP13 -> Kırmızı LED (her LED 220 ohm dirençle)
#   LED katotlari -> GND

from machine import Pin
from time import sleep

# ============ PIN / PIN ============
# Trafik lambası pinleri (yan yana GP11-GP12-GP13)
green_led  = Pin(11, Pin.OUT)      # Yeşil LED: GEÇ
yellow_led = Pin(12, Pin.OUT)      # Sarı LED: HAZIRLAN
red_led    = Pin(13, Pin.OUT)      # Kırmızı LED: DUR

# ============ YARDIMCI FONKSİYON ============
def all_off():
    """
    Tüm LED'leri söndür (DRY prensibi: tekrardan kaçınmak için)
    """
    green_led.value(0)
    yellow_led.value(0)
    red_led.value(0)

print("== BlueGrays · bluegrays.com ==")
print("Trafik Lambasi")
print("Yesil: GP11 | Sari: GP12 | Kirmizi: GP13")

# ============ ANA DÖNGÜ ============
while True:
    # 1) YEŞİL: GEÇ (4 sn)
    all_off()
    green_led.value(1)
    print("[TRAFIK] YESIL — GEC")
    sleep(4)

    # 2) SARI: HAZIRLAN (1.5 sn)
    all_off()
    yellow_led.value(1)
    print("[TRAFIK] SARI — HAZIRLAN")
    sleep(1.5)

    # 3) KIRMIZI: DUR (3 sn)
    all_off()
    red_led.value(1)
    print("[TRAFIK] KIRMIZI — DUR")
    sleep(3)

    # 4) KIRMIZI + SARI: KALKIŞ (1 sn), Avrupa tipi
    # Kalkış hazırlığı: sürücü vitese takar
    yellow_led.value(1)
    print("[TRAFIK] KIRMIZI+SARI — KALKIS")
    sleep(1)
