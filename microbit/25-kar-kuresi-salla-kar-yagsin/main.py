# ─────────────────────────────────────────
#   BlueGrays · bluegrays.com
#   micro:bit Kar Küresi: Salla, Kar Yağsın
# ─────────────────────────────────────────
# Kar taneleri ekranın dibinde birikmiş durur. Kartı salla: taneler
# ekranda savrulur, sonra yavaşça, hafifçe yana kayarak dibe çöker ve üst
# üste yığılır. Ek parça gerekmez.
#
# Pinler:
#   LED -> Kart üstü 5x5 LED ekran
#   ACCEL -> Kart üstü ivmeölçer

from microbit import *
import random

# ============ AYARLAR ============
SWIRL_MS = 1500      # Sallayınca karın savrulma süresi (ms)
FALL_MS = 250        # Düşen karın bir adımının süresi (ms)

# Her tane [x, y]; başta hepsi dipte yığılı: alt satır dolu, bir üstünde üç tane.
flakes = [[0, 4], [1, 4], [2, 4], [3, 4], [4, 4], [1, 3], [2, 3], [3, 3]]


def empty(x, y):
    return all(f[0] != x or f[1] != y for f in flakes)


def draw():
    # Yerine oturan tane parlak (9), düşen tane sönük (5).
    img = Image(5, 5)
    for x, y in flakes:
        landed = y == 4 or not empty(x, y + 1)
        img.set_pixel(x, y, 9 if landed else 5)
    display.show(img)


def scatter():
    # Taneleri birbirinin üstüne binmeden rastgele yerlere dağıt.
    for f in flakes:
        f[0], f[1] = -1, -1
    for f in flakes:
        x, y = random.randint(0, 4), random.randint(0, 4)
        while not empty(x, y):
            x, y = random.randint(0, 4), random.randint(0, 4)
        f[0], f[1] = x, y


draw()

while True:
    if accelerometer.was_gesture("shake"):
        end = running_time() + SWIRL_MS
        while running_time() < end:
            scatter()
            draw()
            sleep(100)
    # Önce alttaki taneler: her tane bir satır iner, bazen bir yana kayar.
    for f in sorted(flakes, key=lambda f: -f[1]):
        x, y = f
        if y < 4:
            side = min(4, max(0, x + random.choice((-1, 0, 0, 1))))
            if empty(side, y + 1):
                f[0], f[1] = side, y + 1
            elif empty(x, y + 1):
                f[1] = y + 1
    draw()
    sleep(FALL_MS)
