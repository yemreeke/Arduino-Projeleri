# ─────────────────────────────────────────
#   BlueGrays · bluegrays.com
#   micro:bit Su Terazisi: Eğimle Kayan Nokta
# ─────────────────────────────────────────
# Kartı eğdikçe ışıklı nokta bir bilye gibi aşağıda kalan kenara doğru
# kayar. Nokta tam ortadaysa kart düz duruyor demektir. Eğimi kartın
# içindeki ivmeölçer ölçer. Ek parça gerekmez.
#
# Pinler:
#   LED -> Kart üstü 5x5 LED ekran
#   ACCEL -> Kart üstü ivmeölçer

from microbit import *

# ============ AYARLAR ============
TILT_MAX = 400       # Bu eğimde nokta kenara ulaşır
LOOP_MS = 50         # Döngü beklemesi (ms)


# Eğim değerini (-TILT_MAX ile TILT_MAX arası) 0-4 arası LED sırasına çevirir.
def to_led(tilt):
    position = (tilt + TILT_MAX) * 5 // (2 * TILT_MAX)
    return max(0, min(4, position))


while True:
    x = to_led(accelerometer.get_x())        # Sağa sola eğim
    y = to_led(accelerometer.get_y())        # Öne arkaya eğim
    display.clear()
    display.set_pixel(x, y, 9)
    sleep(LOOP_MS)
