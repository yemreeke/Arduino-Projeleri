# ─────────────────────────────────────────
#   BlueGrays · bluegrays.com
#   Raspberry Pi Pico LED Halat Çekme Oyunu (NeoPixel Şerit + 2 Buton + Buzzer)
# ─────────────────────────────────────────
# İki oyunculu buton düellosu. Her basışta kendi rengin şeritte bir adım
# ilerler; rengini şeridin sonuna ilk ulaştıran turu kazanır, 3 tur alan
# maçı kazanır. Geri sayımda erken basan 2 adım geri itilir.
#
# Pinler:
#   GP2  -> WS2812B şerit DIN
#   GP14 -> Oyuncu 1 butonu (KIRMIZI)
#   GP16 -> Oyuncu 2 butonu (MAVİ)
#   GP15 -> Buzzer (+)

from machine import Pin, PWM
from neopixel import NeoPixel
import time
import math

# ============ AYARLAR ============
NUM_LEDS = 30          # Şeritteki LED sayısı
BRIGHTNESS = 0.6       # 0-1; 30 LED renkli kullanımda ~0,4 A, USB için uygun
WIN_ROUNDS = 3         # Maçı kazanmak için tur
FALSE_START_STEPS = 2  # Erken basma cezası
SOUND_ON = True        # Ses efektleri

RED = (255, 0, 0)      # Oyuncu 1
BLUE = (0, 60, 255)    # Oyuncu 2

# Düğüm = kırmızı LED sayısı (iki rengin sınırı). İki oyuncu da aynı adım sayısıyla kazanır.
START = NUM_LEDS // 2                   # Başlangıç sınırı
GOAL = min(START, NUM_LEDS - START)     # Kazanmak için adım

# ============ DONANIM ============
strip = NeoPixel(Pin(2), NUM_LEDS)
btn1 = Pin(14, Pin.IN, Pin.PULL_UP)   # Oyuncu 1
btn2 = Pin(16, Pin.IN, Pin.PULL_UP)   # Oyuncu 2
buzzer = PWM(Pin(15))
buzzer.duty_u16(0)


# ============ SES ============
class Sound:
    """
    Bloklamayan nota çalıcı: oyun ses çalarken de butonları okur
    """

    def __init__(self, pwm):
        self.pwm = pwm
        self.queue = []
        self.until = 0

    def play(self, notes):
        # notes = [(frekans, ms), ...], frekans 0 = sus
        if SOUND_ON:
            self.queue = list(notes)
            self.until = 0

    def update(self):
        now = time.ticks_ms()
        if self.until and time.ticks_diff(now, self.until) < 0:
            return
        if not self.queue:
            if self.until:
                self.pwm.duty_u16(0)
                self.until = 0
            return
        freq, ms = self.queue.pop(0)
        if freq:
            self.pwm.freq(freq)
            self.pwm.duty_u16(20000)
        else:
            self.pwm.duty_u16(0)
        self.until = time.ticks_add(now, ms)


sound = Sound(buzzer)


# ============ BUTON ============
class Button:
    """
    15 ms debounce ile yeni basışları yakalar
    """

    def __init__(self, pin):
        self.pin = pin
        self.state = 1
        self.raw = 1
        self.changed = time.ticks_ms()

    def pressed(self):
        now = time.ticks_ms()
        raw = self.pin.value()
        if raw != self.raw:
            self.raw = raw
            self.changed = now
        if time.ticks_diff(now, self.changed) > 15 and raw != self.state:
            self.state = raw
            return raw == 0
        return False

    def sync(self):
        # Eski basışları unut (tur arasında basılı kalan buton ceza almasın)
        self.state = self.raw = self.pin.value()
        self.changed = time.ticks_ms()


b1 = Button(btn1)
b2 = Button(btn2)


# ============ ÇİZİM YARDIMCILARI ============
def dim(color, k=1.0):
    # Rengi genel parlaklık ve k ile ölçekle
    s = BRIGHTNESS * k
    return (int(color[0] * s), int(color[1] * s), int(color[2] * s))


def fill(color, k=1.0):
    c = dim(color, k)
    for i in range(NUM_LEDS):
        strip[i] = c
    strip.write()


def draw_rope(knot):
    # knot kadar LED kırmızı (solda), gerisi mavi (sağda); sınırdaki 2'şer LED parlak "düğüm"
    for i in range(NUM_LEDS):
        if i < knot:
            k = 1.0 if knot - i <= 2 else 0.45   # Düğüme yakın LED'ler parlak
            strip[i] = dim(RED, k)
        else:
            k = 1.0 if i - knot < 2 else 0.45
            strip[i] = dim(BLUE, k)
    strip.write()


def wheel(pos):
    # 0-255 arası değeri gökkuşağı rengine çevir
    pos %= 256
    if pos < 85:
        return (255 - pos * 3, pos * 3, 0)
    if pos < 170:
        pos -= 85
        return (0, 255 - pos * 3, pos * 3)
    pos -= 170
    return (pos * 3, 0, 255 - pos * 3)


def wait_ms(ms):
    # Bekle ama sesi çalmaya devam et
    end = time.ticks_add(time.ticks_ms(), ms)
    while time.ticks_diff(end, time.ticks_ms()) > 0:
        sound.update()
        time.sleep_ms(5)


# ============ OYUN AŞAMALARI ============
def attract():
    # Bekleme: iki renk nefes alır, herhangi bir butona basınca oyun başlar
    print("Baslamak icin bir butona bas")
    b1.sync()
    b2.sync()
    t0 = time.ticks_ms()
    while True:
        sound.update()
        t = time.ticks_diff(time.ticks_ms(), t0)
        k = 0.25 + 0.75 * (math.sin(t / 400) + 1) / 2
        for i in range(NUM_LEDS):
            if i < START:
                strip[i] = dim(RED, k)
            else:
                strip[i] = dim(BLUE, 1.25 - k)   # Ters fazda nefes
        strip.write()
        if b1.pressed() or b2.pressed():
            return
        time.sleep_ms(15)


def countdown():
    # 3-2-1 geri sayım; erken basan ceza alır. Dönüş: başlangıç düğüm konumu
    knot = START
    b1.sync()
    b2.sync()
    colors = [(255, 0, 0), (255, 150, 0), (0, 255, 0)]   # Kırmızı, sarı, yeşil
    for step in range(3):
        fill(colors[step], 0.6)
        if step == 2:
            sound.play([(1200, 200)])   # BAŞLA!
            break
        sound.play([(600, 150)])
        end = time.ticks_add(time.ticks_ms(), 800)
        while time.ticks_diff(end, time.ticks_ms()) > 0:
            sound.update()
            if b1.pressed():
                knot -= FALSE_START_STEPS
                print("Oyuncu 1 erken basti!")
                sound.play([(150, 200)])
            if b2.pressed():
                knot += FALSE_START_STEPS
                print("Oyuncu 2 erken basti!")
                sound.play([(150, 200)])
            time.sleep_ms(5)
    # Ceza düğümü uca kadar itmesin
    return max(START - GOAL + 2, min(START + GOAL - 2, knot))


def play_round(knot):
    # Buton düellosu; düğüm bir uca ulaşınca kazanan döner (1 veya 2)
    draw_rope(knot)
    while True:
        sound.update()
        moved = False
        if b1.pressed():
            knot += 1
            sound.play([(440, 25)])
            moved = True
        if b2.pressed():
            knot -= 1
            sound.play([(660, 25)])
            moved = True
        if moved:
            if knot >= START + GOAL:   # Şerit tamamen kırmızı
                return 1
            if knot <= START - GOAL:   # Şerit tamamen mavi
                return 2
            draw_rope(knot)
        time.sleep_ms(1)


def celebrate_round(winner, scores):
    # Kazanan renk 3 kez yanıp söner, sonra skor noktaları gösterilir
    color = RED if winner == 1 else BLUE
    print("Turu kazanan: Oyuncu", winner, "| Skor:", scores[0], "-", scores[1])
    sound.play([(523, 120), (659, 120), (784, 120), (1047, 300)])
    for _ in range(3):
        fill(color)
        wait_ms(180)
        fill((0, 0, 0))
        wait_ms(120)
    # Skor: soldan kırmızı noktalar, sağdan mavi noktalar
    for i in range(NUM_LEDS):
        strip[i] = (0, 0, 0)
    for s in range(scores[0]):
        strip[s * 2] = dim(RED)
    for s in range(scores[1]):
        strip[NUM_LEDS - 1 - s * 2] = dim(BLUE)
    strip.write()
    wait_ms(1800)


def celebrate_match(winner):
    # Maç sonu: gökkuşağı dalgası ve zafer melodisi
    print("MACI KAZANAN: Oyuncu", winner)
    sound.play([(784, 150), (784, 150), (784, 150), (1047, 450), (0, 80), (988, 150), (1047, 500)])
    t0 = time.ticks_ms()
    while time.ticks_diff(time.ticks_ms(), t0) < 3500:
        sound.update()
        offset = time.ticks_diff(time.ticks_ms(), t0) // 8
        for i in range(NUM_LEDS):
            strip[i] = dim(wheel(i * 256 // NUM_LEDS + offset))
        strip.write()
        time.sleep_ms(15)
    fill(RED if winner == 1 else BLUE)
    wait_ms(1000)


# ============ ANA DÖNGÜ ============
print("== BlueGrays · bluegrays.com ==")
print("Pico LED Halat Cekme")

scores = [0, 0]
while True:
    attract()
    while max(scores) < WIN_ROUNDS:
        start_knot = countdown()
        winner = play_round(start_knot)
        scores[winner - 1] += 1
        celebrate_round(winner, scores)
    celebrate_match(1 if scores[0] > scores[1] else 2)
    scores = [0, 0]
