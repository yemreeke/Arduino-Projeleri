# ─────────────────────────────────────────
#   BlueGrays · bluegrays.com
#   micro:bit Dijital Zar: Salla ve At
# ─────────────────────────────────────────
# Kartı salla: zar bir süre yuvarlanır, sonra 1 ile 6 arasında rastgele
# bir yüzde durur. Sarsıntıyı kartın içindeki ivmeölçer algılar. Ek parça
# gerekmez.
#
# Pinler:
#   LED -> Kart üstü 5x5 LED ekran
#   ACCEL -> Kart üstü ivmeölçer

from microbit import *
import random

# ============ AYARLAR ============
ROLL_STEPS = 8       # Yuvarlanırken gösterilen yüz sayısı
ROLL_MS = 80         # Her yüzün süresi (ms)
LOOP_MS = 50         # Döngü beklemesi (ms)

# Zarın altı yüzü. Her satır ekranın bir satırı; 9 yanan, 0 sönük LED.
DICE = [
    Image("00000:00000:00900:00000:00000"),
    Image("00009:00000:00000:00000:90000"),
    Image("00009:00000:00900:00000:90000"),
    Image("90009:00000:00000:00000:90009"),
    Image("90009:00000:00900:00000:90009"),
    Image("90009:00000:90009:00000:90009"),
]

display.show(DICE[0])

while True:
    if accelerometer.was_gesture("shake"):
        for i in range(ROLL_STEPS):
            display.show(random.choice(DICE))
            sleep(ROLL_MS)
        display.show(random.choice(DICE))    # Sonuç
    sleep(LOOP_MS)
