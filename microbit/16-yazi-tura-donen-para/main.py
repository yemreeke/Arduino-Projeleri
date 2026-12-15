# ─────────────────────────────────────────
#   BlueGrays · bluegrays.com
#   micro:bit Yazı Tura: Dönen Para
# ─────────────────────────────────────────
# Altın logoya dokun: para ekranda döner ve yazı ya da tura gelir. Gülen
# yüz tura, baklava şekli yazı demektir. A butonu kaç tura, B butonu kaç
# yazı geldiğini gösterir. Ek parça gerekmez.
#
# Pinler:
#   LED -> Kart üstü 5x5 LED ekran
#   P5 -> Kart üstü A butonu
#   P11 -> Kart üstü B butonu
#   LOGO -> Dokunmatik logo

from microbit import *
import random

# ============ AYARLAR ============
SPINS = 3            # Paranın dönüş sayısı
SPIN_MS = 80         # Bir dönüş karesinin süresi (ms)
LOOP_MS = 50         # Döngü beklemesi (ms)

# Dönen para: önce önden, sonra yandan, en son kenarından görünür.
COIN = Image("09990:90009:90009:90009:09990")
SIDE = Image("00900:09090:09090:09090:00900")
EDGE = Image("00900:00900:00900:00900:00900")
SPIN = [COIN, SIDE, EDGE, SIDE]

heads = 0
tails = 0
display.show(COIN)

while True:
    if pin_logo.is_touched():
        for turn in range(SPINS):
            display.show(SPIN, delay=SPIN_MS)
        if random.randint(0, 1) == 1:
            heads += 1
            display.show(Image.HAPPY)        # Tura
        else:
            tails += 1
            display.show(Image.DIAMOND)      # Yazı
    elif button_a.was_pressed():
        display.scroll(heads)
        display.show(COIN)
    elif button_b.was_pressed():
        display.scroll(tails)
        display.show(COIN)
    sleep(LOOP_MS)
