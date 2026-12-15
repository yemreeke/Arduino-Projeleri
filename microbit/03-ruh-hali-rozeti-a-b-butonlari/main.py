# ─────────────────────────────────────────
#   BlueGrays · bluegrays.com
#   micro:bit Ruh Hali Rozeti: A ve B Butonlarıyla Yüz İfadeleri
# ─────────────────────────────────────────
# A butonu mutlu, B butonu üzgün, ikisi birlikte şaşkın yüz gösterir. Yüz
# ekranda kalır; beş saniye kimse basmazsa kart uykuya dalar. Ek parça
# gerekmez.
#
# Pinler:
#   LED -> Kart üstü 5x5 LED ekran
#   P5 -> Kart üstü A butonu
#   P11 -> Kart üstü B butonu

from microbit import *

# ============ AYARLAR ============
SLEEP_AFTER_MS = 5000    # Bu kadar süre basılmazsa uyur (ms)
LOOP_MS = 50             # Döngü beklemesi (ms)

last_press = running_time()
display.show(Image.ASLEEP)

while True:
    a = button_a.is_pressed()
    b = button_b.is_pressed()
    if a and b:
        display.show(Image.SURPRISED)
    elif a:
        display.show(Image.HAPPY)
    elif b:
        display.show(Image.SAD)

    # Basış varsa saati sıfırla; uzun süre basılmadıysa uyu.
    if a or b:
        last_press = running_time()
    elif running_time() - last_press > SLEEP_AFTER_MS:
        display.show(Image.ASLEEP)
    sleep(LOOP_MS)
