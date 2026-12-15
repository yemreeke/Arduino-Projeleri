# ─────────────────────────────────────────
#   BlueGrays · bluegrays.com
#   micro:bit Düşürme Beni: Serbest Düşüş Alarmı
# ─────────────────────────────────────────
# Kart elinden kayıp düşmeye başladığını anlar: ekranda şaşkın yüz çıkar
# ve hoparlörden gittikçe incelen bir çığlık duyulur. Düşüşü kartın
# içindeki ivmeölçer algılar. Denerken kartı yastığın üstüne bırak. Ek
# parça gerekmez.
#
# Pinler:
#   LED -> Kart üstü 5x5 LED ekran
#   ACCEL -> Kart üstü ivmeölçer
#   SPEAKER -> Kart üstü hoparlör

from microbit import *
import music

# ============ AYARLAR ============
VOLUME = 200         # Ses düzeyi, 0-255
FACE_MS = 1500       # Yüzün ekranda kalma süresi (ms)
LOOP_MS = 20         # Döngü beklemesi (ms)

set_volume(VOLUME)
display.show(Image.HAPPY)

while True:
    if accelerometer.was_gesture("freefall"):
        display.show(Image.SURPRISED)
        # Çığlık: ses 600 Hz'den 1500 Hz'e hızla tırmanır.
        for pitch in range(600, 1600, 100):
            music.pitch(pitch, 40)
        sleep(FACE_MS)
        display.show(Image.HAPPY)
    sleep(LOOP_MS)
