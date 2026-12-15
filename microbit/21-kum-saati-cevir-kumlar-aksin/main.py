# ─────────────────────────────────────────
#   BlueGrays · bluegrays.com
#   micro:bit Kum Saati: Çevir, Kumlar Aksın
# ─────────────────────────────────────────
# Kartı logo yukarıda olacak şekilde dik tut: üstteki on kum tanesi birer
# birer aşağı akar, 30 saniye sonra hepsi dipte olur ve hoparlör zil
# çalar. Kartı ters çevir: kumlar yeniden akmaya başlar. Ek parça
# gerekmez.
#
# Pinler:
#   LED -> Kart üstü 5x5 LED ekran
#   ACCEL -> Kart üstü ivmeölçer
#   SPEAKER -> Kart üstü hoparlör

from microbit import *
import music

# ============ AYARLAR ============
GRAINS = 10          # Kum tanesi sayısı
STEP_MS = 3000       # Her 3 sn'de bir tane: 10 x 3 sn = 30 sn
NECK_MS = 300        # Tanenin boyunda görünme süresi (ms)
FLIP_LEVEL = 300     # Bu eğimde kart ters sayılır (mg)

# Alt haznenin yerleri, dolma sırasıyla: önce en alt satır, sonra bir üstü. Üst hazne bunun ayna
# görüntüsüdür.
SLOTS = [(2, 4), (1, 4), (3, 4), (0, 4), (4, 4), (2, 3), (1, 3), (3, 3), (0, 3), (4, 3)]

upper = GRAINS
flipped = False


def draw(neck):
    # Kart ters çevrilince her nokta 180 derece döner: kumlar yine aşağı akar.
    img = Image(5, 5)
    dots = []
    for i in range(GRAINS):
        x, y = SLOTS[i]
        if i < GRAINS - upper:
            dots.append((x, y))
        if i < upper:
            dots.append((4 - x, 4 - y))
    if neck:
        dots.append((2, 2))
    for x, y in dots:
        if flipped:
            x, y = 4 - x, 4 - y
        img.set_pixel(x, y, 9)
    display.show(img)


draw(False)
last = running_time()

while True:
    tilt = accelerometer.get_y()
    if (tilt > FLIP_LEVEL and not flipped) or (tilt < -FLIP_LEVEL and flipped):
        flipped = not flipped
        upper = GRAINS - upper
        last = running_time()
        draw(False)
    if upper > 0 and running_time() - last >= STEP_MS:
        draw(True)
        sleep(NECK_MS)
        upper -= 1
        last += STEP_MS
        draw(False)
        if upper == 0:
            music.play(music.BA_DING)
    sleep(50)
