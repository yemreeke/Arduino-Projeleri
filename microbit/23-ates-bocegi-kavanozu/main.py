# ─────────────────────────────────────────
#   BlueGrays · bluegrays.com
#   micro:bit Ateş Böceği Kavanozu: Karanlıkta Çoğalan Işıklar
# ─────────────────────────────────────────
# Ekrandaki ateş böcekleri rastgele yerlerde yavaşça parlayıp söner. LED
# ekran ortamın ışığını da ölçer: oda karardıkça aynı anda yanan böcek
# sayısı artar. Ek parça gerekmez.
#
# Pinler:
#   LED -> Kart üstü 5x5 LED ekran, ışığı da ölçer

from microbit import *
import random

# ============ AYARLAR ============
MAX_FLIES = 6        # Tam karanlıkta en çok böcek
FRAME_MS = 80        # Bir animasyon karesinin süresi (ms)
LIGHT_EVERY = 10     # Işık kaç karede bir ölçülür

flies = []           # Her böcek: [x, y, parlaklık, yön]
target = 1
frame = 0

while True:
    # Karanlık arttıkça hedef böcek sayısı büyür: düzey 0'da 6, 214 ve üstünde 1.
    if frame % LIGHT_EVERY == 0:
        light = display.read_light_level()
        target = MAX_FLIES - MAX_FLIES * light // 256
    if len(flies) < target and random.randint(0, 3) == 0:
        x, y = random.randint(0, 4), random.randint(0, 4)
        if all(f[0] != x or f[1] != y for f in flies):
            flies.append([x, y, 0, 1])
    # Her böcek her karede bir kademe parlar; 9'a varınca aynı hızla söner.
    img = Image(5, 5)
    for f in flies:
        f[2] += f[3]
        if f[2] == 9:
            f[3] = -1
        img.set_pixel(f[0], f[1], f[2])
    flies = [f for f in flies if f[2] > 0]
    display.show(img)
    frame += 1
    sleep(FRAME_MS)
