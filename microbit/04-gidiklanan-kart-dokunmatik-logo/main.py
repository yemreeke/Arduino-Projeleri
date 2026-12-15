# ─────────────────────────────────────────
#   BlueGrays · bluegrays.com
#   Gıdıklanan micro:bit: Dokunmatik Logoyla Kıkırdayan Kart
# ─────────────────────────────────────────
# Ekranın üstündeki altın rengi logoya dokununca micro:bit kıkırdar ve
# yüzü sağa sola sallanır. Parmağını çekince sakin yüzüne döner. Ek parça
# gerekmez.
#
# Pinler:
#   LED -> Kart üstü 5x5 LED ekran
#   LOGO -> Dokunmatik logo
#   SPEAKER -> Kart üstü hoparlör

from microbit import *

# ============ AYARLAR ============
VOLUME = 150         # Ses düzeyi, 0-255
WIGGLES = 6          # Bir gıdıklamada kaç kez sallanır
WIGGLE_MS = 120      # Bir sallanma adımı (ms)
LOOP_MS = 50         # Döngü beklemesi (ms)

set_volume(VOLUME)
display.show(Image.SMILE)

while True:
    if pin_logo.is_touched():
        # Ses arka planda çalar; bu sırada yüz sağa sola kayar.
        audio.play(Sound.GIGGLE, wait=False)
        for i in range(WIGGLES):
            display.show(Image.HAPPY.shift_left(1))
            sleep(WIGGLE_MS)
            display.show(Image.HAPPY.shift_right(1))
            sleep(WIGGLE_MS)
        display.show(Image.SMILE)
    sleep(LOOP_MS)
