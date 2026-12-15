# ─────────────────────────────────────────
#   BlueGrays · bluegrays.com
#   micro:bit Sessiz Kütüphane: Gürültü Ölçer
# ─────────────────────────────────────────
# Mikrofon ortamdaki sesi ölçer, ekran son beş ölçümü sütun grafiği olarak
# çizer: ses yükseldikçe sütunlar uzar. Ses sınırın üstüne çıkınca ekranda
# kızgın yüz belirir. Ek parça gerekmez.
#
# Pinler:
#   LED -> Kart üstü 5x5 LED ekran
#   MIC -> Kart üstü mikrofon

from microbit import *

# ============ AYARLAR ============
LIMIT = 160          # Bunun üstü gürültü sayılır, 0-255
STEP = 40            # Bir LED'e karşılık gelen ses düzeyi
FACE_MS = 1000       # Yüzün ekranda kalma süresi (ms)
SAMPLE_MS = 200      # Ölçümler arası bekleme (ms)

levels = [0, 0, 0, 0, 0]

while True:
    level = microphone.sound_level()
    if level > LIMIT:
        display.show(Image.ANGRY)
        sleep(FACE_MS)
    # En eski ölçümü at, yenisini sona ekle: grafik sola doğru kayar.
    levels = levels[1:] + [level]
    for x in range(5):
        height = min(5, levels[x] // STEP)
        for y in range(5):
            display.set_pixel(x, 4 - y, 9 if y < height else 0)
    sleep(SAMPLE_MS)
