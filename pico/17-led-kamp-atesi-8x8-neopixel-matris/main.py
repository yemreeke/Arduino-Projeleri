# ─────────────────────────────────────────
#   BlueGrays · bluegrays.com
#   Raspberry Pi Pico LED Kamp Ateşi (8x8 NeoPixel Matris + Potansiyometre + Buzzer)
# ─────────────────────────────────────────
# 8x8 NeoPixel matriste gerçekçi ateş animasyonu. Potansiyometre alevin
# boyunu ayarlar, kısa buton basışı renk temasını değiştirir (Ateş, Gaz,
# Büyü, Ametist), uzun basış çıtırtı sesini açar/kapatır.
#
# Pinler:
#   GP2  -> 8x8 matris DIN
#   GP26 -> Potansiyometre orta bacak (ADC0)
#   GP14 -> Buton (diğer ucu GND)
#   GP17 -> Buzzer (+)

from machine import Pin, PWM, ADC
from neopixel import NeoPixel
import time
import random

# ============ AYARLAR ============
W = 8                  # Sütun
H = 8                  # Satır
SERPENTINE = False     # Zigzag kablolu panel ise True
BRIGHTNESS = 0.4       # 0-1; Wokwi renkleri birebir çizer, 0.4 alevi net gösterir
                       # USB 2.0 (500 mA) ile 0.15-0.2 önerilir, daha parlak için harici 5V
FRAME_MS = 35          # Kare süresi (~28 FPS)
LONG_PRESS_MS = 900    # Ses aç/kapat için basılı tutma

# ============ DONANIM ============
matrix = NeoPixel(Pin(2), W * H)
pot = ADC(26)                           # ADC0
button = Pin(14, Pin.IN, Pin.PULL_UP)
buzzer = PWM(Pin(17))
buzzer.duty_u16(0)

# ============ DURUM ============
# heat[x][y]: sütun x, y = 0 en alt satır; 0 = soğuk, 255 = en sıcak
heat = [[0] * H for _ in range(W)]
theme = 0
THEME_NAMES = ["Ates", "Gaz", "Buyu", "Ametist"]
sound_on = True


# ============ RENK PALETİ ============
def heat_color(t):
    # Isıyı (0-255) temaya göre renge çevir: siyah -> koyu -> parlak -> beyaz
    t192 = (t * 191) // 255
    ramp = (t192 & 0x3F) << 2      # Her bölgede 0-252 rampa
    if t192 & 0x80:
        r, g, b = 255, 255, ramp   # En sıcak: sarı -> beyaz
    elif t192 & 0x40:
        r, g, b = 255, ramp, 0     # Orta: kırmızı -> sarı
    else:
        r, g, b = ramp, 0, 0       # Soğuk: siyah -> kırmızı
    if theme == 1:
        r, b = b, r                # Gaz: mavi alev
    elif theme == 2:
        r, g = g, r                # Büyü: yeşil alev
    elif theme == 3:
        b = max(b, r * 3 // 4)     # Ametist: mor alev
        g = g // 2
    return (int(r * BRIGHTNESS), int(g * BRIGHTNESS), int(b * BRIGHTNESS))


def pixel_index(x, row):
    # row 0 = üst satır
    if SERPENTINE and row % 2 == 1:
        return row * W + (W - 1 - x)
    return row * W + x


# ============ ATEŞ SİMÜLASYONU ============
def fire_step(intensity):
    # intensity 0-1: alev boyu. Yüksek = az soğutma + çok kıvılcım
    cooling = int(115 - 55 * intensity)    # 115 (kısa alev) -> 60 (uzun)
    sparking = int(70 + 150 * intensity)   # 70 -> 220 (/255 olasılık)
    max_cool = (cooling * 10) // H + 2

    for x in range(W):
        col = heat[x]
        # 1) Her hücre biraz soğur
        for y in range(H):
            c = col[y] - random.getrandbits(8) % max_cool
            col[y] = c if c > 0 else 0
        # 2) Isı yukarı taşınır ve yayılır
        for y in range(H - 1, 1, -1):
            col[y] = (col[y - 1] + col[y - 2] + col[y - 2]) // 3
        # 3) Tabanda rastgele kıvılcım
        if random.getrandbits(8) < sparking:
            y = random.getrandbits(1)
            col[y] = min(255, col[y] + 160 + random.getrandbits(6))

    # 4) Komşu sütunlarla hafif karışım: alev daha doğal dalgalanır
    for y in range(2, H):
        row_vals = [heat[x][y] for x in range(W)]
        for x in range(W):
            left = row_vals[x - 1] if x > 0 else row_vals[x]
            right = row_vals[x + 1] if x < W - 1 else row_vals[x]
            heat[x][y] = (row_vals[x] * 2 + left + right) // 4


def render():
    for x in range(W):
        for y in range(H):
            matrix[pixel_index(x, H - 1 - y)] = heat_color(heat[x][y])
    matrix.write()


# ============ ÇITIRTI SESİ ============
def crackle(intensity):
    # Rastgele çok kısa "tik" sesleri = odun çıtırtısı
    if not sound_on:
        return
    if random.getrandbits(8) < int(10 + 50 * intensity):
        buzzer.freq(1500 + random.getrandbits(12))   # 1500-5595 Hz
        buzzer.duty_u16(6000)
        time.sleep_ms(2 + random.getrandbits(2))
        buzzer.duty_u16(0)


def beep(freq, ms):
    buzzer.freq(freq)
    buzzer.duty_u16(20000)
    time.sleep_ms(ms)
    buzzer.duty_u16(0)


# ============ BUTON ============
btn_state = 1
btn_raw = 1
btn_changed = time.ticks_ms()
press_start = 0
long_done = False


def handle_button():
    # Kısa basış = tema, uzun basış = ses aç/kapat
    global btn_state, btn_raw, btn_changed, press_start, long_done, theme, sound_on
    now = time.ticks_ms()
    raw = button.value()
    if raw != btn_raw:
        btn_raw = raw
        btn_changed = now
    if time.ticks_diff(now, btn_changed) > 25 and raw != btn_state:
        btn_state = raw
        if raw == 0:
            press_start = now
            long_done = False
        elif not long_done:
            theme = (theme + 1) % len(THEME_NAMES)
            print("Tema:", THEME_NAMES[theme])
            beep(1200, 30)
    if btn_state == 0 and not long_done and time.ticks_diff(now, press_start) > LONG_PRESS_MS:
        long_done = True
        sound_on = not sound_on
        print("Ses:", "ACIK" if sound_on else "KAPALI")
        beep(1600 if sound_on else 500, 80)


# ============ ANA DÖNGÜ ============
print("== BlueGrays · bluegrays.com ==")
print("Pico 8x8 Kamp Atesi")
print("Pot = alev boyu | Kisa basis = tema | Uzun basis = ses")

smooth = pot.read_u16() / 65535
while True:
    start = time.ticks_ms()
    handle_button()

    # Pot değerini yumuşat (titreme alevi zıplatmasın)
    smooth += (pot.read_u16() / 65535 - smooth) * 0.2
    fire_step(smooth)
    render()
    crackle(smooth)

    # Sabit kare hızı
    spent = time.ticks_diff(time.ticks_ms(), start)
    if spent < FRAME_MS:
        time.sleep_ms(FRAME_MS - spent)
