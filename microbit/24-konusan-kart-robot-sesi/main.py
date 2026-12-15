# ─────────────────────────────────────────
#   BlueGrays · bluegrays.com
#   micro:bit Konuşan Kart: Robot Sesiyle Sayılar
# ─────────────────────────────────────────
# A butonuna her basışta kart bir sonraki sayıyı ekranda gösterir ve robot
# sesiyle söyler (1'den 9'a, sonra yeniden 1). B butonu ağzı açık bir
# yüzle selam verir. speech modülü yalnız İngilizce okur. Ek parça
# gerekmez.
#
# Pinler:
#   LED -> Kart üstü 5x5 LED ekran
#   P5 -> Kart üstü A butonu
#   P11 -> Kart üstü B butonu
#   SPEAKER -> Kart üstü hoparlör

from microbit import *
import speech

# ============ AYARLAR ============
LOOP_MS = 50         # Döngü beklemesi (ms)
GREETING = "Hello, I am a micro bit."

# speech İngilizce yazılmış kelimeleri okur: rakam yerine sayının adı yazılır.
WORDS = ["one", "two", "three", "four", "five", "six", "seven", "eight", "nine"]

count = 0
display.show(Image.HAPPY)

while True:
    if button_a.was_pressed():
        count = count % len(WORDS) + 1
        display.show(count)
        speech.say(WORDS[count - 1])
    if button_b.was_pressed():
        # Konuşurken ağız açık (SURPRISED), bitince gülen yüz geri gelir.
        display.show(Image.SURPRISED)
        speech.say(GREETING)
        display.show(Image.HAPPY)
    sleep(LOOP_MS)
