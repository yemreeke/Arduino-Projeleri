# ─────────────────────────────────────────
#   BlueGrays · bluegrays.com
#   micro:bit Cep Termometresi
# ─────────────────────────────────────────
# Kart sıcaklığı kendi içindeki sensörle ölçer ve ekranda yükselen bir
# sütunla gösterir: her satır 5 derecedir. A butonuna basınca sıcaklık
# sayı olarak kayar. Ek parça gerekmez.
#
# Pinler:
#   LED -> Kart üstü 5x5 LED ekran
#   P5 -> Kart üstü A butonu

from microbit import *

# ============ AYARLAR ============
BASE_TEMP = 10       # En alt satırın sıcaklığı (C)
STEP_TEMP = 5        # Her satır kaç derece
CHECK_MS = 500       # Ölçümler arası bekleme (ms)


# Sıcaklığa göre alttan yukarı 1-5 satır yakar.
def show_column(temp):
    rows = (temp - BASE_TEMP) // STEP_TEMP + 1
    rows = max(1, min(5, rows))
    display.clear()
    for row in range(rows):
        display.set_pixel(2, 4 - row, 9)


while True:
    temp = temperature()
    if button_a.was_pressed():
        display.scroll(str(temp) + "C")
    show_column(temp)
    sleep(CHECK_MS)
