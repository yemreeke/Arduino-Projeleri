# ─────────────────────────────────────────
#   BlueGrays · bluegrays.com
#   micro:bit Mum Üfle: Mikrofonla Sönen Alev
# ─────────────────────────────────────────
# Ekranda alevi titreyen bir mum yanar. Mikrofona doğru üfle: alev söner,
# yalnızca mum kalır. Altın logoya dokununca mum yeniden yanar. Ek parça
# gerekmez.
#
# Pinler:
#   LED -> Kart üstü 5x5 LED ekran
#   MIC -> Kart üstü mikrofon
#   LOGO -> Dokunmatik logo

from microbit import *
import random

# ============ AYARLAR ============
BLOW_LEVEL = 120     # Bunun üstü üfleme sayılır, 0-255
FLICKER_MS = 120     # Alevin değişme aralığı (ms)

# Alevin üç hali: dik, sağa yatık, sola yatık. Rakamlar LED parlaklığıdır (0-9).
FLAMES = [
    Image("00900:09790:09590:00900:09990"),
    Image("00090:00970:09590:00900:09990"),
    Image("09000:07900:09590:00900:09990"),
]
CANDLE = Image("00000:00000:00000:00900:09990")

lit = True

while True:
    if lit:
        display.show(random.choice(FLAMES))
        if microphone.sound_level() > BLOW_LEVEL:
            lit = False
            display.show(CANDLE)
    elif pin_logo.is_touched():
        lit = True
    sleep(FLICKER_MS)
