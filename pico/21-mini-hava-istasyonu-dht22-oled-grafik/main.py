# ─────────────────────────────────────────
#   BlueGrays · bluegrays.com
#   Raspberry Pi Pico Mini Hava İstasyonu (DHT22 + OLED Grafik)
# ─────────────────────────────────────────
# DHT22 sıcaklığı ve nemi ölçer. OLED ekranın üstünde değeri büyük
# rakamlarla, altında son 60 ölçümün çizgi grafiğini gösterir. Sıcaklık ve
# nem sayfaları 4 sn'de bir değişir; ok işareti eğilimi gösterir.
#
# Pinler:
#   GP2  -> OLED SDA (I2C1)
#   GP3  -> OLED SCL (I2C1)
#   GP28 -> DHT22 veri (SDA)
#   3V3  -> OLED VCC, DHT22 VCC
#   GND  -> OLED GND, DHT22 GND

from machine import Pin, I2C
import framebuf
import dht
import math
import time

# ============ AYARLAR ============
SAMPLE_MS = 2000       # DHT22 okuma aralığı (en az 2 sn)
CHART_MS = 2000        # Grafiğe yeni nokta aralığı
                       # 60000 yaparsan grafik son 1 saati gösterir (dakika ortalaması)
READS_PER_POINT = max(1, CHART_MS // SAMPLE_MS)
PAGE_MS = 4000         # Sıcaklık / nem sayfa süresi
HISTORY = 60           # Grafikteki nokta sayısı
FAHRENHEIT = False     # True = sıcaklık F olarak
TEMP_MIN_SPAN = 2.0    # Grafiğin en dar sıcaklık aralığı
HUM_MIN_SPAN = 6.0     # Grafiğin en dar nem aralığı (%)
TREND_POINTS = 5       # Eğilim oku kaç nokta öncesine bakar
OLED_ADDR = 0x3C       # OLED I2C adresi


# ============ OLED SÜRÜCÜSÜ (SSD1306, I2C)
# Ayrı kütüphane gerekmez: framebuf tabanlı küçük SSD1306 sürücüsü.
class SSD1306(framebuf.FrameBuffer):
    def __init__(self, i2c, width=128, height=64, addr=0x3C):
        self.i2c = i2c
        self.addr = addr
        self.width = width
        self.height = height
        self.pages = height // 8
        self.buffer = bytearray(self.pages * width)
        super().__init__(self.buffer, width, height, framebuf.MONO_VLSB)
        self.cmd = bytearray(2)
        self.data = [b"\x40", self.buffer]     # 0x40 = veri başlangıcı
        for c in (0xAE, 0x20, 0x00, 0x40, 0xA1, 0xA8, height - 1, 0xC8, 0xD3, 0x00,
                  0xDA, 0x12, 0xD5, 0x80, 0xD9, 0xF1, 0xDB, 0x30, 0x81, 0xCF,
                  0xA4, 0xA6, 0x8D, 0x14, 0xAF):
            self.write_cmd(c)                  # Başlatma komutları
        self.fill(0)
        self.show()

    def write_cmd(self, c):
        self.cmd[0] = 0x80                     # Komut baytı
        self.cmd[1] = c
        self.i2c.writeto(self.addr, self.cmd)

    def invert(self, on):
        self.write_cmd(0xA7 if on else 0xA6)   # Renkleri ters çevir

    def show(self):
        # Tüm ekranı (1024 bayt) tek seferde gönder
        for c in (0x21, 0, self.width - 1, 0x22, 0, self.pages - 1):
            self.write_cmd(c)
        self.i2c.writevto(self.addr, self.data)


_glyph_cache = {}


def _glyph(ch):
    # Karakterin 8x8 piksellerini bir kez hesapla, sakla
    g = _glyph_cache.get(ch)
    if g is None:
        fb = framebuf.FrameBuffer(bytearray(8), 8, 8, framebuf.MONO_VLSB)
        fb.text(ch, 0, 0, 1)
        g = [(x, y) for x in range(8) for y in range(8) if fb.pixel(x, y)]
        _glyph_cache[ch] = g
    return g


def big_width(s, scale):
    # Büyük yazının piksel genişliği (nokta ve iki nokta dar)
    return sum(2 if ch in ".:" else 8 for ch in s) * scale


def big_text(fb, s, x, y, scale=2, color=1):
    # 8x8 yazıyı 'scale' kat büyüterek çiz
    for ch in s:
        shift = 3 if ch in ".:" else 0
        for gx, gy in _glyph(ch):
            fb.fill_rect(x + (gx - shift) * scale, y + gy * scale, scale, scale, color)
        x += (2 if ch in ".:" else 8) * scale
    return x


def center_text(fb, s, y, color=1):
    fb.text(s, (fb.width - len(s) * 8) // 2, y, color)


# ============ DONANIM ============
i2c = I2C(1, sda=Pin(2), scl=Pin(3), freq=400_000)
oled = SSD1306(i2c, addr=OLED_ADDR)
sensor = dht.DHT22(Pin(28))

# ============ KÜÇÜK RAKAMLAR (3x5) ============
# Grafik eksen etiketleri için; her rakam 15 bit (soldan sağa, yukarıdan aşağı)
TINY = {
    "0": 0b111101101101111, "1": 0b010110010010111, "2": 0b111001111100111,
    "3": 0b111001111001111, "4": 0b101101111001001, "5": 0b111100111001111,
    "6": 0b111100111101111, "7": 0b111001001001001, "8": 0b111101111101111,
    "9": 0b111101111001111, "-": 0b000000111000000,
}


def tiny_text(s, x, y):
    for ch in s:
        bits = TINY.get(ch, 0)
        for i in range(15):
            if bits & (1 << (14 - i)):
                oled.pixel(x + i % 3, y + i // 3, 1)
        x += 4


# ============ DURUM ============
UNIT = "F" if FAHRENHEIT else "C"
temps = []             # Grafik noktaları: sıcaklık
hums = []              # Grafik noktaları: nem
temp = None            # Son okunan değer
hum = None
sensor_ok = False
acc_t = 0.0            # Grafik aralığında toplam (ortalama için)
acc_h = 0.0
acc_n = 0
page = 0               # 0 = sıcaklık, 1 = nem
live = False           # Yanıp sönen "canlı" noktası

CHART_TOP = 41         # Grafik alanı (y)
CHART_BOT = 63


def fmt(v):
    # En fazla 4 karakter: "24.5", "-9.5", "-12", "100"
    if v <= -9.95 or v >= 99.95:
        return "%d" % round(v)
    return "%.1f" % v


def read_sensor():
    try:
        sensor.measure()
        t = sensor.temperature()
        h = sensor.humidity()
    except OSError:
        return None
    if FAHRENHEIT:
        t = t * 9 / 5 + 32
    return t, h


def push(values, v):
    values.append(v)
    if len(values) > HISTORY:
        values.pop(0)


# ============ ÇİZİM ============
def draw_header():
    label = "TEMP" if page == 0 else "HUM"
    w = len(label) * 8 + 3
    oled.fill_rect(0, 0, w, 10, 1)             # Etiket kutusu
    oled.text(label, 2, 1, 0)
    # Sağda diğer ölçüm küçük yazılır
    if sensor_ok:
        other = "HUM %d%%" % round(hum) if page == 0 else "TEMP %s%s" % (fmt(temp), UNIT)
    else:
        other = "SENSOR?"
    oled.text(other, 120 - len(other) * 8, 1, 1)
    if live:
        oled.fill_rect(124, 3, 3, 3, 1)        # Canlı nokta


def draw_arrow(values, threshold):
    # Son nokta TREND_POINTS önceki noktayla kıyaslanır: artış, düşüş, sabit
    if len(values) < 2:
        return
    old = values[max(0, len(values) - 1 - TREND_POINTS)]
    diff = values[-1] - old
    cx, top = 120, 17
    if diff > threshold:
        for i in range(5):
            oled.hline(cx - i, top + i, 2 * i + 1, 1)
        oled.fill_rect(cx - 1, top + 5, 3, 6, 1)
    elif diff < -threshold:
        oled.fill_rect(cx - 1, top, 3, 6, 1)
        for i in range(5):
            oled.hline(cx - i, top + 10 - i, 2 * i + 1, 1)
    else:
        oled.fill_rect(cx - 4, top + 3, 9, 2, 1)
        oled.fill_rect(cx - 4, top + 7, 9, 2, 1)


def draw_value():
    value = temp if page == 0 else hum
    if not sensor_ok or value is None:
        center_text(oled, "NO SENSOR", 17)
        center_text(oled, "CHECK WIRING", 28)
        return
    x = big_text(oled, fmt(value), 2, 14, 3)
    if page == 0:
        oled.ellipse(x + 4, 16, 2, 2, 1)       # Derece işareti
        big_text(oled, UNIT, x + 8, 14, 2)
        draw_arrow(temps, 0.2)
    else:
        big_text(oled, "%", x + 3, 14, 2)
        draw_arrow(hums, 1.0)


def draw_chart(values, min_span):
    n = len(values)
    if n == 0:
        return
    lo = min(values)
    hi = max(values)
    if hi - lo < min_span:
        mid = (hi + lo) / 2
        lo = mid - min_span / 2
        hi = mid + min_span / 2
    # Eksen tam sayı sınırlarla çizilir, etiketler grafikle birebir
    lo_i = math.floor(lo)
    hi_i = math.ceil(hi)
    lo_s = "%d" % lo_i
    hi_s = "%d" % hi_i
    x0 = max(len(lo_s), len(hi_s)) * 4 + 1     # Grafiğin sol kenarı
    tiny_text(hi_s, x0 - 1 - len(hi_s) * 4, CHART_TOP)
    tiny_text(lo_s, x0 - 1 - len(lo_s) * 4, CHART_BOT - 4)
    for x in range(x0, 128, 4):                # Üst/alt kesikli çizgi
        oled.pixel(x, CHART_TOP, 1)
        oled.pixel(x, CHART_BOT, 1)

    span = hi_i - lo_i
    height = CHART_BOT - CHART_TOP
    # 60 noktadan azsa çizgi tüm genişliğe yayılır; tek nokta düz çizgidir
    if n == 1:
        values = values * 2
        n = 2
    step = (127 - x0) / (n - 1)
    pts = []
    for i, v in enumerate(values):
        pts.append((x0 + round(i * step), CHART_BOT - round((v - lo_i) * height / span)))
    for i in range(1, len(pts)):
        (ax, ay), (bx, by) = pts[i - 1], pts[i]
        oled.line(ax, ay, bx, by, 1)
        # Eğrinin altı seyrek noktalarla doldurulur
        for x in range(ax + (ax & 1), bx, 2):
            y = ay + (by - ay) * (x - ax) // (bx - ax) if bx != ax else ay
            for yy in range(y + 3, CHART_BOT, 3):
                oled.pixel(x, yy, 1)
    lx, ly = pts[-1]
    oled.fill_rect(lx - 1, ly - 1, 3, 3, 1)    # En yeni nokta


def draw():
    oled.fill(0)
    draw_header()
    draw_value()
    for x in range(0, 128, 2):                 # Ayraç
        oled.pixel(x, 38, 1)
    if page == 0:
        draw_chart(temps, TEMP_MIN_SPAN * (1.8 if FAHRENHEIT else 1))
    else:
        draw_chart(hums, HUM_MIN_SPAN)
    oled.show()


# ============ ANA DÖNGÜ ============
print("== BlueGrays · bluegrays.com ==")
print("Pico Mini Hava Istasyonu")
print("DHT22 her %d sn okunur (aralik: %d sn)" % (SAMPLE_MS // 1000, SAMPLE_MS // 1000))

now = time.ticks_ms()
next_sample = now
next_page = time.ticks_add(now, PAGE_MS)
next_blink = now

while True:
    now = time.ticks_ms()
    dirty = False

    # 1) Sensörü oku
    if time.ticks_diff(now, next_sample) >= 0:
        next_sample = time.ticks_add(next_sample, SAMPLE_MS)
        reading = read_sensor()
        if reading:
            temp, hum = reading
            sensor_ok = True
            acc_t += temp
            acc_h += hum
            acc_n += 1
            print("Sicaklik: %.1f %s | Nem: %.1f %%" % (temp, UNIT, hum))
        else:
            sensor_ok = False
            print("DHT22 okunamadi, kablolari kontrol et")
        # 2) Grafiğe ortalama nokta ekle (ilki hemen)
        if acc_n and (not temps or acc_n >= READS_PER_POINT):
            push(temps, acc_t / acc_n)
            push(hums, acc_h / acc_n)
            acc_t = acc_h = 0.0
            acc_n = 0
        dirty = True

    # 3) Sayfa değiştir
    if time.ticks_diff(now, next_page) >= 0:
        next_page = time.ticks_add(next_page, PAGE_MS)
        page ^= 1
        dirty = True

    # 4) Canlı nokta yanıp söner
    if time.ticks_diff(now, next_blink) >= 0:
        next_blink = time.ticks_add(next_blink, 500)
        live = not live
        dirty = True

    if dirty:
        draw()
    time.sleep_ms(20)
