# ─────────────────────────────────────────
#   BlueGrays · bluegrays.com
#   micro:bit Gece Lambası: Güneş mi, Ay mı
# ─────────────────────────────────────────
# LED ekran ortamın ışığını da ölçer. Ortam aydınlıksa ekranda güneş
# görünür; ortam kararınca ekranda parlak bir ay belirir ve gece lambası
# olur. Ek parça gerekmez.
#
# Pinler:
#   LED -> Kart üstü 5x5 LED ekran, ışığı da ölçer

from microbit import *

# ============ AYARLAR ============
DARK_LEVEL = 40      # Bunun altı karanlık sayılır, 0-255
CHECK_MS = 500       # Ölçümler arası bekleme (ms)

SUN = Image("90909:09990:99999:09990:90909")
MOON = Image("09990:99900:99000:99900:09990")

while True:
    light = display.read_light_level()
    if light < DARK_LEVEL:
        display.show(MOON)
    else:
        display.show(SUN)
    sleep(CHECK_MS)
