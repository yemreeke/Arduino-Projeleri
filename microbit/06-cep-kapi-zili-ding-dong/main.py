# ─────────────────────────────────────────
#   BlueGrays · bluegrays.com
#   micro:bit Cep Kapı Zili: Ding Dong
# ─────────────────────────────────────────
# A butonuna basınca kart üstü hoparlörden iki notalı kapı zili çalar. B
# butonu hazır melodilerden birini çalar. Çalarken ekranda nota, beklerken
# ev simgesi görünür. Ek parça gerekmez.
#
# Pinler:
#   LED -> Kart üstü 5x5 LED ekran
#   P5 -> Kart üstü A butonu
#   P11 -> Kart üstü B butonu
#   SPEAKER -> Kart üstü hoparlör

from microbit import *
import music

# ============ AYARLAR ============
VOLUME = 150         # Ses düzeyi, 0-255
LOOP_MS = 50         # Döngü beklemesi (ms)

# Nota yazımı: harf nota adı, sayı oktav, iki noktadan sonraki sayı süre.
DING_DONG = ["e5:4", "c5:8"]

set_volume(VOLUME)
display.show(Image.HOUSE)

while True:
    if button_a.was_pressed():
        display.show(Image.MUSIC_QUAVERS)
        music.play(DING_DONG)
        display.show(Image.HOUSE)
    elif button_b.was_pressed():
        display.show(Image.MUSIC_CROTCHET)
        music.play(music.POWER_UP)           # Hazır melodi
        display.show(Image.HOUSE)
    sleep(LOOP_MS)
