# ─────────────────────────────────────────
#   BlueGrays · bluegrays.com
#   micro:bit Cep Müzik Kutusu: Hazır Melodiler
# ─────────────────────────────────────────
# B butonu bir sonraki melodiye, A bir öncekine geçer; her melodinin
# ekranda kendi simgesi var. Altın logoya dokununca seçili melodi
# hoparlörden çalar. Ek parça gerekmez.
#
# Pinler:
#   LED -> Kart üstü 5x5 LED ekran
#   P5 -> Kart üstü A butonu
#   P11 -> Kart üstü B butonu
#   LOGO -> Dokunmatik logo
#   SPEAKER -> Kart üstü hoparlör

from microbit import *
import music

# ============ AYARLAR ============
LOOP_MS = 50         # Döngü beklemesi (ms)

# Her satır bir melodi ve onun simgesi: önce hazır melodi, sonra seçerken görünen resim.
TUNES = [
    (music.BIRTHDAY, Image.HEART),
    (music.ENTERTAINER, Image.HAPPY),
    (music.RINGTONE, Image.MUSIC_QUAVER),
    (music.FUNK, Image.DUCK),
    (music.DADADADUM, Image.SURPRISED),
]

choice = 0
display.show(TUNES[choice][1])

while True:
    # % listenin sonundan başa, başından sona sarar.
    if button_b.was_pressed():
        choice = (choice + 1) % len(TUNES)
        display.show(TUNES[choice][1])
    if button_a.was_pressed():
        choice = (choice - 1) % len(TUNES)
        display.show(TUNES[choice][1])
    if pin_logo.is_touched():
        music.play(TUNES[choice][0])
    sleep(LOOP_MS)
