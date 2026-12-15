# ─────────────────────────────────────────
#   BlueGrays · bluegrays.com
#   Raspberry Pi Pico Trafik Lambası 4 Mod Buton Seçici (State Machine, GP11-13 + GP4)
# ─────────────────────────────────────────
# Tek butonla 4 mod arasında geçilir: Normal döngü (kırmızı -> sarı ->
# yeşil), yalnız kırmızı, sarı flaş ve kapalı. Durum makinesi ve
# time.ticks_ms() ile beklemesiz zamanlama kullanılır; buton her an
# algılanır.
#
# Pinler:
#   GP11 -> Yeşil LED
#   GP12 -> Sarı LED
#   GP13 -> Kırmızı LED (her LED 220 ohm dirençle)
#   GP4  -> Buton (diğer ucu GND)

from machine import Pin
import time

# ============ LED'LER ============
green  = Pin(11, Pin.OUT)   # Yeşil
yellow = Pin(12, Pin.OUT)   # Sarı
red    = Pin(13, Pin.OUT)   # Kırmızı

# ============ BUTON ============
button = Pin(4, Pin.IN, Pin.PULL_UP)   # Basınca 0

# ============ DURUM ============
# Mod: 0 normal döngü, 1 yalnız kırmızı, 2 sarı flaş, 3 kapalı
mode = 0
last_btn = 1                 # Önceki buton değeri
blink_state = False          # Sarı flaş durumu
last_tick = time.ticks_ms()  # Son flaş değişimi

# ============ NORMAL DÖNGÜ ============
normal_step = 0                     # 0: kırmızı, 1: sarı, 2: yeşil
normal_last = time.ticks_ms()       # Adımın başlangıcı
NORMAL_TIMES = [3000, 1000, 3000]   # Kırmızı, Sarı, Yeşil
LEDS = [red, yellow, green]

def all_off():
    # Tüm LED'leri söndür
    red.off(); yellow.off(); green.off()

# ============ ANA DÖNGÜ ============
while True:
    btn = button.value()

    # ---- Buton basıldı (1 -> 0): mod değişimi ----
    if last_btn == 1 and btn == 0:
        mode = (mode + 1) % 4
        all_off()
        normal_step = 0
        normal_last = time.ticks_ms()
        time.sleep_ms(200)   # Zıplama önleme
    last_btn = btn

    now = time.ticks_ms()

    # ---- Mod 0: Normal trafik lambası döngüsü ----
    if mode == 0:
        if time.ticks_diff(now, normal_last) > NORMAL_TIMES[normal_step]:
            normal_step = (normal_step + 1) % 3
            normal_last = now
        all_off()
        LEDS[normal_step].on()

    # ---- Mod 1: Sadece kırmızı (dur) ----
    elif mode == 1:
        all_off(); red.on()

    # ---- Mod 2: Sarı flaş, 0.4 sn (dikkat/gece) ----
    elif mode == 2:
        if time.ticks_diff(now, last_tick) > 400:
            blink_state = not blink_state
            yellow.value(blink_state)
            last_tick = now
            red.off(); green.off()

    # ---- Mod 3: Kapalı ----
    else:
        all_off()

    time.sleep_ms(10)
