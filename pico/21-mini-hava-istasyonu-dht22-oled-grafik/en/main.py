# ─────────────────────────────────────────
#   BlueGrays · bluegrays.com
#   Raspberry Pi Pico Mini Weather Station (DHT22 + OLED Chart)
# ─────────────────────────────────────────
# The DHT22 measures temperature and humidity. The top of the OLED shows
# the value in big digits, the bottom a line chart of the last 60
# readings. Temperature and humidity pages switch every 4 s; an arrow
# shows the trend.
#
# Pins:
#   GP2  -> OLED SDA (I2C1)
#   GP3  -> OLED SCL (I2C1)
#   GP28 -> DHT22 data (SDA)
#   3V3  -> OLED VCC, DHT22 VCC
#   GND  -> OLED GND, DHT22 GND

from machine import Pin, I2C
import framebuf
import dht
import math
import time

# ============ SETTINGS ============
SAMPLE_MS = 2000       # DHT22 read interval (2 s minimum)
CHART_MS = 2000        # New chart point interval
                       # Set 60000 and the chart shows the last hour (minute averages)
READS_PER_POINT = max(1, CHART_MS // SAMPLE_MS)
PAGE_MS = 4000         # Temperature / humidity page time
HISTORY = 60           # Points on the chart
FAHRENHEIT = False     # True = temperature in F
TEMP_MIN_SPAN = 2.0    # Narrowest temperature range
HUM_MIN_SPAN = 6.0     # Narrowest humidity range (%)
TREND_POINTS = 5       # Trend arrow looks N points back
OLED_ADDR = 0x3C       # OLED I2C address


# ============ OLED SURUCUSU (SSD1306, OLED DRIVER ============
# No extra library needed: a small framebuf based SSD1306 driver.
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
        self.data = [b"\x40", self.buffer]     # data prefix
        for c in (0xAE, 0x20, 0x00, 0x40, 0xA1, 0xA8, height - 1, 0xC8, 0xD3, 0x00,
                  0xDA, 0x12, 0xD5, 0x80, 0xD9, 0xF1, 0xDB, 0x30, 0x81, 0xCF,
                  0xA4, 0xA6, 0x8D, 0x14, 0xAF):
            self.write_cmd(c)                  # Init commands
        self.fill(0)
        self.show()

    def write_cmd(self, c):
        self.cmd[0] = 0x80                     # Command byte
        self.cmd[1] = c
        self.i2c.writeto(self.addr, self.cmd)

    def invert(self, on):
        self.write_cmd(0xA7 if on else 0xA6)   # Invert colors

    def show(self):
        # Send the whole screen (1024 bytes) in one go
        for c in (0x21, 0, self.width - 1, 0x22, 0, self.pages - 1):
            self.write_cmd(c)
        self.i2c.writevto(self.addr, self.data)


_glyph_cache = {}


def _glyph(ch):
    # Compute a character's 8x8 pixels once and cache them
    g = _glyph_cache.get(ch)
    if g is None:
        fb = framebuf.FrameBuffer(bytearray(8), 8, 8, framebuf.MONO_VLSB)
        fb.text(ch, 0, 0, 1)
        g = [(x, y) for x in range(8) for y in range(8) if fb.pixel(x, y)]
        _glyph_cache[ch] = g
    return g


def big_width(s, scale):
    # Pixel width of big text (dot and colon are narrow)
    return sum(2 if ch in ".:" else 8 for ch in s) * scale


def big_text(fb, s, x, y, scale=2, color=1):
    # Draw 8x8 text magnified 'scale' times
    for ch in s:
        shift = 3 if ch in ".:" else 0
        for gx, gy in _glyph(ch):
            fb.fill_rect(x + (gx - shift) * scale, y + gy * scale, scale, scale, color)
        x += (2 if ch in ".:" else 8) * scale
    return x


def center_text(fb, s, y, color=1):
    fb.text(s, (fb.width - len(s) * 8) // 2, y, color)


# ============ HARDWARE ============
i2c = I2C(1, sda=Pin(2), scl=Pin(3), freq=400_000)
oled = SSD1306(i2c, addr=OLED_ADDR)
sensor = dht.DHT22(Pin(28))

# ============ TINY DIGITS (3x5) ============
# For chart axis labels; each digit is 15 bits (left to right, top to bottom)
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


# ============ STATE ============
UNIT = "F" if FAHRENHEIT else "C"
temps = []             # Chart points: temperature
hums = []              # Chart points: humidity
temp = None            # Last reading
hum = None
sensor_ok = False
acc_t = 0.0            # Sum for the interval average
acc_h = 0.0
acc_n = 0
page = 0               # 0 = temperature, 1 = humidity
live = False           # Blinking "live" dot

CHART_TOP = 41         # Chart area (y)
CHART_BOT = 63


def fmt(v):
    # At most 4 characters: "24.5", "-9.5", "-12", "100"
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


# ============ DRAWING ============
def draw_header():
    label = "TEMP" if page == 0 else "HUM"
    w = len(label) * 8 + 3
    oled.fill_rect(0, 0, w, 10, 1)             # Label box
    oled.text(label, 2, 1, 0)
    # The other reading is shown small on the right
    if sensor_ok:
        other = "HUM %d%%" % round(hum) if page == 0 else "TEMP %s%s" % (fmt(temp), UNIT)
    else:
        other = "SENSOR?"
    oled.text(other, 120 - len(other) * 8, 1, 1)
    if live:
        oled.fill_rect(124, 3, 3, 3, 1)        # Live dot


def draw_arrow(values, threshold):
    # The last point is compared with TREND_POINTS earlier: rising, falling, flat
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
        oled.ellipse(x + 4, 16, 2, 2, 1)       # Degree sign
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
    # The axis uses whole-number limits, so labels match the chart exactly
    lo_i = math.floor(lo)
    hi_i = math.ceil(hi)
    lo_s = "%d" % lo_i
    hi_s = "%d" % hi_i
    x0 = max(len(lo_s), len(hi_s)) * 4 + 1     # Chart left edge
    tiny_text(hi_s, x0 - 1 - len(hi_s) * 4, CHART_TOP)
    tiny_text(lo_s, x0 - 1 - len(lo_s) * 4, CHART_BOT - 4)
    for x in range(x0, 128, 4):                # Top/bottom dotted lines
        oled.pixel(x, CHART_TOP, 1)
        oled.pixel(x, CHART_BOT, 1)

    span = hi_i - lo_i
    height = CHART_BOT - CHART_TOP
    # With fewer than 60 points the line spans the full width; one point is a flat line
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
        # Sparse dots fill under the curve
        for x in range(ax + (ax & 1), bx, 2):
            y = ay + (by - ay) * (x - ax) // (bx - ax) if bx != ax else ay
            for yy in range(y + 3, CHART_BOT, 3):
                oled.pixel(x, yy, 1)
    lx, ly = pts[-1]
    oled.fill_rect(lx - 1, ly - 1, 3, 3, 1)    # Newest point


def draw():
    oled.fill(0)
    draw_header()
    draw_value()
    for x in range(0, 128, 2):                 # Separator
        oled.pixel(x, 38, 1)
    if page == 0:
        draw_chart(temps, TEMP_MIN_SPAN * (1.8 if FAHRENHEIT else 1))
    else:
        draw_chart(hums, HUM_MIN_SPAN)
    oled.show()


# ============ MAIN LOOP ============
print("== BlueGrays · bluegrays.com ==")
print("Mini Weather Station")
print("DHT22 is read every %d s (interval: %d s)" % (SAMPLE_MS // 1000, SAMPLE_MS // 1000))

now = time.ticks_ms()
next_sample = now
next_page = time.ticks_add(now, PAGE_MS)
next_blink = now

while True:
    now = time.ticks_ms()
    dirty = False

    # Read the sensor
    if time.ticks_diff(now, next_sample) >= 0:
        next_sample = time.ticks_add(next_sample, SAMPLE_MS)
        reading = read_sensor()
        if reading:
            temp, hum = reading
            sensor_ok = True
            acc_t += temp
            acc_h += hum
            acc_n += 1
            print("Temp: %.1f %s | Humidity: %.1f %%" % (temp, UNIT, hum))
        else:
            sensor_ok = False
            print("DHT22 read failed, check the wiring")
        # Add the averaged point (first at once)
        if acc_n and (not temps or acc_n >= READS_PER_POINT):
            push(temps, acc_t / acc_n)
            push(hums, acc_h / acc_n)
            acc_t = acc_h = 0.0
            acc_n = 0
        dirty = True

    # Switch page
    if time.ticks_diff(now, next_page) >= 0:
        next_page = time.ticks_add(next_page, PAGE_MS)
        page ^= 1
        dirty = True

    # The live dot blinks
    if time.ticks_diff(now, next_blink) >= 0:
        next_blink = time.ticks_add(next_blink, 500)
        live = not live
        dirty = True

    if dirty:
        draw()
    time.sleep_ms(20)
