# ─────────────────────────────────────────
#   BlueGrays · bluegrays.com
#   micro:bit Hızlı Parmak: Refleks Ölçer
# ─────────────────────────────────────────
# A butonuna bas ve bekle. Rastgele bir anda bütün ekran yanar: o anda
# A'ya olabildiğince çabuk bas. Tepki süren milisaniye olarak ekrandan
# kayar. Erken basarsan çarpı çıkar. Ek parça gerekmez.
#
# Pinler:
#   LED -> Kart üstü 5x5 LED ekran
#   P5 -> Kart üstü A butonu
#   SPEAKER -> Kart üstü hoparlör

from microbit import *
import music
import random

# ============ AYARLAR ============
VOLUME = 150         # Ses düzeyi, 0-255
WAIT_MIN_MS = 1500   # En kısa bekleme (ms)
WAIT_MAX_MS = 4000   # En uzun bekleme (ms)
LOOP_MS = 50         # Döngü beklemesi (ms)

FULL = Image("99999:99999:99999:99999:99999")

set_volume(VOLUME)

while True:
    display.show(Image.ARROW_W)              # A'ya bas
    while not button_a.was_pressed():
        sleep(LOOP_MS)
    display.show(Image.DIAMOND_SMALL)        # Hazır ol
    sleep(random.randint(WAIT_MIN_MS, WAIT_MAX_MS))
    if button_a.was_pressed():               # Erken basıldı
        display.show(Image.NO)
        music.pitch(220, 500)
        sleep(1000)
    else:
        display.show(FULL)
        start = running_time()
        while not button_a.was_pressed():
            sleep(1)
        reaction = running_time() - start    # Tepki süresi (ms)
        music.pitch(880, 100)
        display.scroll(reaction)
