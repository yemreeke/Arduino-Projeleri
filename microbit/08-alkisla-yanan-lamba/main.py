# ─────────────────────────────────────────
#   BlueGrays · bluegrays.com
#   micro:bit Alkışla Yanan Lamba
# ─────────────────────────────────────────
# Bir kez alkışla: LED ekranın tamamı lamba gibi yanar. Bir alkış daha
# lambayı söndürür. Sesi kartın üstündeki mikrofon duyar. Ek parça
# gerekmez.
#
# Pinler:
#   LED -> Kart üstü 5x5 LED ekran
#   MIC -> Kart üstü mikrofon

from microbit import *

# ============ AYARLAR ============
CLAP_LEVEL = 150     # Alkış sayılan ses düzeyi, 0-255
LOOP_MS = 50         # Döngü beklemesi (ms)

LAMP = Image("99999:99999:99999:99999:99999")

microphone.set_threshold(SoundEvent.LOUD, CLAP_LEVEL)
lamp_on = False

while True:
    # Son bakıştan beri yüksek bir ses duyulduysa lambanın durumunu tersine çevir.
    if microphone.was_event(SoundEvent.LOUD):
        lamp_on = not lamp_on
        if lamp_on:
            display.show(LAMP)
        else:
            display.clear()
    sleep(LOOP_MS)
