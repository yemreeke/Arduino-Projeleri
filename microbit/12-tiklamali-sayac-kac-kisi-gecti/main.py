# ─────────────────────────────────────────
#   BlueGrays · bluegrays.com
#   micro:bit Tıklamalı Sayaç: Kaç Kişi Geçti
# ─────────────────────────────────────────
# A butonu sayıyı bir artırır, B butonu bir azaltır, altın logoya
# dokununca sayaç sıfırlanır. Sayı LED ekranda görünür; iki basamaklı
# sayılar kayarak geçer. Kapıdan geçenleri ya da attığın turları saymak
# için kullan. Ek parça gerekmez.
#
# Pinler:
#   LED -> Kart üstü 5x5 LED ekran
#   P5 -> Kart üstü A butonu
#   P11 -> Kart üstü B butonu
#   LOGO -> Dokunmatik logo

from microbit import *

# ============ AYARLAR ============
LOOP_MS = 50         # Döngü beklemesi (ms)


# Tek basamak ekrana sığar; daha büyük sayılar arka planda durmadan kayar.
def show_count(number):
    if number < 10:
        display.show(number)
    else:
        display.scroll(number, wait=False, loop=True)


count = 0
show_count(count)

while True:
    # get_presses son sorudan beri kaç kez basıldığını verir: hızlı basışlar kaybolmaz.
    change = button_a.get_presses() - button_b.get_presses()
    if pin_logo.is_touched() and count != 0:
        count = 0
        show_count(count)
    elif change != 0:
        count = max(0, count + change)       # Sıfırın altına inmez
        show_count(count)
    sleep(LOOP_MS)
