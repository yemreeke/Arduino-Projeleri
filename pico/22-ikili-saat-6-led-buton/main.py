# ─────────────────────────────────────────
#   BlueGrays · bluegrays.com
#   Raspberry Pi Pico İkili Saat (6 LED + Buton)
# ─────────────────────────────────────────
# Saati ikili (binary) sayılarla gösteren saat. 6 LED 32-16-8-4-2-1
# basamaklarıdır; yanan LED'lerin toplamı değeri verir. Butona kısa basış
# saniye, dakika ve saat arasında geçer; uzun basış seçili alanı ayarlar.
# Her tam saatte LED'lerde bir ışık turu döner, karttaki LED saniyeyi
# atar.
#
# Pinler:
#   GP2  -> LED 1 (bit 0), 220 ohm dirençle
#   GP3  -> LED 2 (bit 1), 220 ohm dirençle
#   GP4  -> LED 4 (bit 2), 220 ohm dirençle
#   GP5  -> LED 8 (bit 3), 220 ohm dirençle
#   GP6  -> LED 16 (bit 4), 220 ohm dirençle
#   GP7  -> LED 32 (bit 5), 220 ohm dirençle
#   GP15 -> Buton (diğer ucu GND)
#   LED  -> Karttaki LED (saniye atımı)
#   GND  -> LED katotları, buton

from machine import Pin
import time

# ============ AYARLAR ============
START_TIME = (12, 59, 50)  # Açılış saati (saat, dakika, saniye)
SEC, MIN, HOUR = range(3)
START_MODE = SEC       # Açılışta gösterilen alan
LONG_MS = 800          # Uzun basış süresi
DEBOUNCE_MS = 20       # Buton titreşim süresi
MODE_MS = 500          # Mod işaretinin süresi
BLINK_MS = 300         # Ayar modunda yanıp sönme
SET_TIMEOUT_MS = 10000 # Bu kadar basılmazsa ayar kaydedilir
SWEEP_STEP_MS = 60     # Tam saat ışık turunda adım
SWEEP_ROUNDS = 2       # Işık turu sayısı
TICK_MS = 100          # Karttaki LED'in yanma süresi
LOOP_MS = 5            # Döngü adımı

# Sırayla bit 0 (1) ... bit 5 (32)
LED_PINS = (2, 3, 4, 5, 6, 7)
MODE_NAMES = ("SANIYE", "DAKIKA", "SAAT")
# Mod işareti: soldan 1, 2 ya da 3 LED (saniye, dakika, saat)
MODE_MARKS = (0b100000, 0b110000, 0b111000)


# ============ DONANIM ============
leds = [Pin(gp, Pin.OUT, value=0) for gp in LED_PINS]
# "LED" adı Pico'da da Pico W'de de karttaki LED'i bulur (Pico W'de GP pini değil)
tick_led = Pin("LED", Pin.OUT, value=0)   # Pico'nun karttaki LED'i


class Button:
    # Pull-up'lı buton: basınca 0 okunur. update() 1 = basıldı, -1 = bırakıldı
    def __init__(self, gp):
        self.pin = Pin(gp, Pin.IN, Pin.PULL_UP)
        self.down = False
        self.changed_at = time.ticks_ms()

    def update(self, now):
        pressed = self.pin.value() == 0
        if pressed != self.down and time.ticks_diff(now, self.changed_at) >= DEBOUNCE_MS:
            self.down = pressed
            self.changed_at = now
            return 1 if pressed else -1
        return 0

    def held_ms(self, now):
        return time.ticks_diff(now, self.changed_at)


button = Button(15)
shown = -1                 # LED'lerdeki son desen


def show_bits(pattern):
    # Desen değiştiyse 6 LED'i yaz: bit i -> LED i
    global shown
    if pattern == shown:
        return
    shown = pattern
    for i, led in enumerate(leds):
        led.value((pattern >> i) & 1)


def binary(v):
    # 6 haneli ikili yazı, örnek 13 -> 001101
    return "".join("1" if v >> i & 1 else "0" for i in range(5, -1, -1))


# ============ SAAT ============
clock_s = (START_TIME[0] * 3600 + START_TIME[1] * 60 + START_TIME[2]) % 86400
start = time.ticks_ms()
next_second = time.ticks_add(start, 1000)
tick_off_at = start


def hms():
    return clock_s // 3600, clock_s // 60 % 60, clock_s % 60


def field_value(m):
    h, mi, s = hms()
    return (s, mi, h)[m]


def time_text():
    return "%02d:%02d:%02d" % hms()


# ============ DURUM ============
mode = START_MODE
setting = False            # Ayar modu
long_done = False          # Bu basışta uzun basış işlendi
marker_until = start       # Mod işaretinin bitiş zamanı
sweep_at = None            # Işık turunun başlangıcı
blink_ref = start          # Yanıp sönmenin başlangıcı
last_press = start         # Ayar modunda son basış


def report(prefix):
    v = field_value(mode)
    print("%s %s: %d = %s  (%s)" % (prefix, MODE_NAMES[mode], v, binary(v), time_text()))


def save_setting(now):
    global setting
    setting = False
    print("Saat ayarlandi: %s" % time_text())


def on_short(now):
    global mode, marker_until, clock_s, blink_ref, last_press
    if setting:
        # Ayar modunda her kısa basış seçili alanı 1 artırır
        h, mi, s = hms()
        if mode == HOUR:
            h = (h + 1) % 24
        else:
            mi = (mi + 1) % 60
        clock_s = h * 3600 + mi * 60 + s
        blink_ref = now
        last_press = now
        report("+1")
    else:
        mode = (mode + 1) % 3
        marker_until = time.ticks_add(now, MODE_MS)
        report("Mod")


def on_long(now):
    global setting, clock_s, next_second, blink_ref, last_press
    if setting:
        if mode == MIN:
            # Dakika ayarlanınca saniye sıfırdan başlar
            clock_s -= clock_s % 60
            next_second = time.ticks_add(now, 1000)
        save_setting(now)
    elif mode == SEC:
        # Saniye modunda uzun basış saniyeyi sıfırlar (radyo sinyaliyle eşitleme)
        clock_s -= clock_s % 60
        next_second = time.ticks_add(now, 1000)
        print("Saniye sifirlandi: %s" % time_text())
    else:
        setting = True
        blink_ref = now
        last_press = now
        report("Ayar")


def frame(now):
    # O anki LED deseni: ışık turu > mod işareti > ayar (yanıp söner) > değer
    if sweep_at is not None:
        step = time.ticks_diff(now, sweep_at) // SWEEP_STEP_MS
        pos = step % 10
        return 1 << (pos if pos < 6 else 10 - pos)     # 0..5..1 ileri geri
    if time.ticks_diff(marker_until, now) > 0:
        return MODE_MARKS[mode]
    if setting and time.ticks_diff(now, blink_ref) // BLINK_MS % 2:
        return 0
    return field_value(mode)


# ============ ANA DÖNGÜ ============
print("== BlueGrays · bluegrays.com ==")
print("Pico Ikili Saat")
print("Kisa basis: alan degistir, uzun basis: ayarla")
print("LED'ler: 32 16 8 4 2 1")
report("Mod")

next_loop = time.ticks_ms()
while True:
    now = time.ticks_ms()

    # Saniye sayacı: bir sonraki saniye bir öncekine eklenir, kayma olmaz
    if time.ticks_diff(now, next_second) >= 0:
        next_second = time.ticks_add(next_second, 1000)
        clock_s = (clock_s + 1) % 86400
        tick_led.value(1)
        tick_off_at = time.ticks_add(now, TICK_MS)
        if clock_s % 60 == 0:
            print("Saat %s" % time_text()[:5])
        if clock_s % 3600 == 0 and not setting:
            sweep_at = now                 # Tam saat: ışık turu
    if not setting and time.ticks_diff(now, tick_off_at) >= 0:
        tick_led.value(0)
    if sweep_at is not None and time.ticks_diff(now, sweep_at) >= SWEEP_STEP_MS * 10 * SWEEP_ROUNDS:
        sweep_at = None

    # Buton: kısa basış bırakınca, uzun basış LONG_MS dolunca (bırakmadan) işlenir
    b = button.update(now)
    if b == 1:
        long_done = False
        sweep_at = None                    # Basış ışık turunu keser
    elif button.down and not long_done and button.held_ms(now) >= LONG_MS:
        long_done = True
        on_long(now)
    elif b == -1 and not long_done:
        on_short(now)

    if setting:
        tick_led.value(1)          # Ayarda karttaki LED yanık
        if time.ticks_diff(now, last_press) >= SET_TIMEOUT_MS:
            save_setting(now)

    show_bits(frame(now))

    # Sabit adım: bir sonraki 5 ms'ye kadar bekle
    next_loop = time.ticks_add(next_loop, LOOP_MS)
    wait = time.ticks_diff(next_loop, time.ticks_ms())
    if wait > 0:
        time.sleep_ms(wait)
    else:
        next_loop = time.ticks_ms()
