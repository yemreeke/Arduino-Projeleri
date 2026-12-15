# ─────────────────────────────────────────
#   BlueGrays · bluegrays.com
#   micro:bit İsim Rozeti: LED Ekranda Kayan Yazı
# ─────────────────────────────────────────
# Adın LED ekranda sağdan sola kayar, ardından gülen yüz görünür ve her
# şey baştan başlar. Kartı pil kutusuyla yakana takarsan isim rozeti olur.
# Ek parça gerekmez.
#
# Pinler:
#   LED -> Kart üstü 5x5 LED ekran

from microbit import *

# ============ AYARLAR ============
NAME = "ADA"         # Buraya kendi adını yaz
SCROLL_MS = 120      # Kayma hızı: küçük sayı daha hızlı
FACE_MS = 1500       # Yüzün ekranda kalma süresi (ms)

while True:
    display.scroll(NAME, delay=SCROLL_MS)
    display.show(Image.HAPPY)
    sleep(FACE_MS)
