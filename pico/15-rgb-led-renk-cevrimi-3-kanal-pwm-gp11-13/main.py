# ─────────────────────────────────────────
#   BlueGrays · bluegrays.com
#   Raspberry Pi Pico RGB LED Renk Çevrimi (3 Kanal PWM, GP11-13)
# ─────────────────────────────────────────
# Üç PWM kanalı ile RGB LED'de renk karışımı: LED 8 renk arasında 0.5
# sn'de bir döner. set_color() 0-255 değerlerini 16 bit PWM'e çevirir.
# Ortak anot LED için COMMON_ANODE = True yapılır.
#
# Pinler:
#   GP13 -> RGB LED R (220 ohm dirençle)
#   GP12 -> RGB LED G (220 ohm dirençle)
#   GP11 -> RGB LED B (220 ohm dirençle)
#   Ortak katot -> GND

from machine import Pin, PWM
from time import sleep_ms

COMMON_ANODE = False   # Ortak anot LED ise True yap

# ============ PWM KANALLARI ============
r = PWM(Pin(13)); r.freq(1000)   # Kırmızı
g = PWM(Pin(12)); g.freq(1000)   # Yeşil
b = PWM(Pin(11)); b.freq(1000)   # Mavi

# Rengi ayarlar: her kanal 0-255
def set_color(red, green, blue):
    # 0-255 değerini 16-bit'e çevir (x257)
    for channel, value in ((r, red), (g, green), (b, blue)):
        if COMMON_ANODE:            # Ortak anotta değer ters
            value = 255 - value
        channel.duty_u16(value * 257)

# ============ RENK LİSTESİ ============
COLORS = [
    (255, 0, 0),       # Kırmızı
    (255, 165, 0),     # Turuncu
    (255, 255, 0),     # Sarı
    (0, 255, 0),       # Yeşil
    (0, 255, 255),     # Camgöbeği
    (0, 0, 255),       # Mavi
    (128, 0, 128),     # Mor
    (255, 255, 255),   # Beyaz
]

# ============ ANA DÖNGÜ ============
while True:
    # Her renk 0.5 sn yanar
    for k, y, m in COLORS:
        set_color(k, y, m)
        sleep_ms(500)
