# ─────────────────────────────────────────
#   BlueGrays · bluegrays.com
#   micro:bit Taş Kağıt Makas: Salla ve Oyna
# ─────────────────────────────────────────
# Kartı salla: ekranda 3, 2, 1 sayılır, sonra rastgele taş, kağıt ya da
# makas çıkar. Arkadaşınla aynı anda sallayın ve kimin kazandığına bakın.
# Ek parça gerekmez.
#
# Pinler:
#   LED -> Kart üstü 5x5 LED ekran
#   ACCEL -> Kart üstü ivmeölçer

from microbit import *
import random

# ============ AYARLAR ============
COUNT_MS = 400       # Her sayının ekranda kalma süresi (ms)
LOOP_MS = 50         # Döngü beklemesi (ms)

# Taş küçük dolu kare, kağıt büyük boş kare, makas ise hazır görüntüdür.
ROCK = Image("00000:09990:09990:09990:00000")
PAPER = Image("99999:90009:90009:90009:99999")
HANDS = [ROCK, PAPER, Image.SCISSORS]

display.show(Image.TARGET)

while True:
    if accelerometer.was_gesture("shake"):
        for number in [3, 2, 1]:
            display.show(number)
            sleep(COUNT_MS)
        display.show(random.choice(HANDS))   # Sonuç
    sleep(LOOP_MS)
