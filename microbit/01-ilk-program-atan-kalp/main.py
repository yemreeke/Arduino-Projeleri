# ─────────────────────────────────────────
#   BlueGrays · bluegrays.com
#   micro:bit ile İlk Program: Atan Kalp
# ─────────────────────────────────────────
# micro:bit'in LED ekranında büyük ve küçük kalp sırayla yanar. Gerçek
# kalp gibi iki kez üst üste atar, sonra kısa bir süre dinlenir. Ek parça
# gerekmez.
#
# Pinler:
#   LED -> Kart üstü 5x5 LED ekran

from microbit import *

# ============ AYARLAR ============
BEAT_MS = 120        # Bir vuruşun yarısı (ms)
REST_MS = 520        # İki atış arasındaki dinlenme (ms)


# Bir vuruş: kalp büyür, sonra küçülür.
def beat():
    display.show(Image.HEART)
    sleep(BEAT_MS)
    display.show(Image.HEART_SMALL)
    sleep(BEAT_MS)


while True:
    beat()
    beat()
    sleep(REST_MS)   # Dinlenme
