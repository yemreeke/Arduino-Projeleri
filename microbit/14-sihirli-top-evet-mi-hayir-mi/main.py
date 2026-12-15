# ─────────────────────────────────────────
#   BlueGrays · bluegrays.com
#   micro:bit Sihirli Top: Evet mi, Hayır mı
# ─────────────────────────────────────────
# Aklından evet ya da hayır diye yanıtlanacak bir soru geçir ve kartı
# salla. Top bir süre düşünür, sonra yanıt verir: tik evet, çarpı hayır,
# şaşkın yüz belki demektir. Her yanıtın kendi sesi vardır. Ek parça
# gerekmez.
#
# Pinler:
#   LED -> Kart üstü 5x5 LED ekran
#   ACCEL -> Kart üstü ivmeölçer
#   SPEAKER -> Kart üstü hoparlör

from microbit import *
import music
import random

# ============ AYARLAR ============
VOLUME = 150         # Ses düzeyi, 0-255
THINK_MS = 100       # Düşünürken her karenin süresi (ms)
BEEP_MS = 300        # Yanıt sesinin süresi (ms)
LOOP_MS = 50         # Döngü beklemesi (ms)

# Yanıtlar ve sesleri aynı sırada durur: evet ince, hayır kalın, belki ikisinin arası.
ANSWERS = [Image.YES, Image.NO, Image.CONFUSED]
TONES = [880, 220, 440]

set_volume(VOLUME)
display.show(8)

while True:
    if accelerometer.was_gesture("shake"):
        display.show(Image.ALL_CLOCKS, delay=THINK_MS)
        pick = random.randrange(3)
        display.show(ANSWERS[pick])
        music.pitch(TONES[pick], BEEP_MS)
    sleep(LOOP_MS)
