# ─────────────────────────────────────────
#   BlueGrays · bluegrays.com
#   micro:bit Dijital Pusula: Kuzeyi Gösteren Ok
# ─────────────────────────────────────────
# Kart, içindeki pusulayla kuzeyi bulur ve LED ekrandaki ok hep kuzeyi
# gösterir. Kartı çevirdikçe ok da döner. İlk çalışmada kartı eğerek
# ekranı doldurman istenir: pusula böyle ayarlanır. Ek parça gerekmez.
#
# Pinler:
#   LED -> Kart üstü 5x5 LED ekran
#   COMPASS -> Kart üstü pusula

from microbit import *

# ============ AYARLAR ============
LOOP_MS = 100        # Döngü beklemesi (ms)

while True:
    heading = compass.heading()          # 0-359 derece, 0 = kuzey
    # Kuzey, kartın üstüne göre saat yönünde bu kadar derece ötededir.
    turn = (360 - heading) % 360
    # Sekiz ok var, her biri 45 derecelik bir dilime bakar; en yakın olanı seç.
    arrow = ((turn + 22) // 45) % 8
    display.show(Image.ALL_ARROWS[arrow])
    sleep(LOOP_MS)
