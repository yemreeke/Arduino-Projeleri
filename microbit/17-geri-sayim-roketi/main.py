# ─────────────────────────────────────────
#   BlueGrays · bluegrays.com
#   micro:bit Geri Sayım Roketi
# ─────────────────────────────────────────
# B butonuna bas: ekranda 9'dan 1'e geri sayım başlar ve her saniye bir
# tik sesi duyulur. Sayım bitince roket ekranın üstünden çıkıp gider, ses
# de gittikçe incelir. Ek parça gerekmez.
#
# Pinler:
#   LED -> Kart üstü 5x5 LED ekran
#   P11 -> Kart üstü B butonu
#   SPEAKER -> Kart üstü hoparlör

from microbit import *
import music

# ============ AYARLAR ============
VOLUME = 150         # Ses düzeyi, 0-255
COUNT_FROM = 9       # Geri sayımın başladığı sayı
TICK_MS = 100        # Tik sesinin süresi (ms)
STEP_MS = 150        # Roketin bir satır yükselme süresi (ms)
LOOP_MS = 50         # Döngü beklemesi (ms)

ROCKET = Image("00900:09990:09990:09990:90909")

set_volume(VOLUME)
display.show(ROCKET)

while True:
    if button_b.was_pressed():
        for number in range(COUNT_FROM, 0, -1):
            display.show(number)
            music.pitch(440, TICK_MS)
            sleep(1000 - TICK_MS)
        # Kalkış: roket her adımda bir satır yukarı kayar, ses 100 Hz incelir.
        for step in range(6):
            display.show(ROCKET.shift_up(step))
            music.pitch(300 + step * 100, STEP_MS)
        sleep(1000)
        display.show(ROCKET)
    sleep(LOOP_MS)
