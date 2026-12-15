# ─────────────────────────────────────────
#   BlueGrays · bluegrays.com
#   Raspberry Pi Pico LED Campfire (8x8 NeoPixel Matrix + Potentiometer + Buzzer)
# ─────────────────────────────────────────
# Realistic fire animation on an 8x8 NeoPixel matrix. The potentiometer
# sets the flame height, a short button press changes the theme (Fire,
# Gas, Magic, Amethyst) and a long press toggles the crackle sound.
#
# Pins:
#   GP2  -> matrix DIN (VDD -> VBUS, VSS -> GND)
#   GP26 -> Potentiometer wiper (ADC0)
#   GP14 -> Button (other leg to GND)
#   GP17 -> Buzzer (+)

from machine import Pin, PWM, ADC
from neopixel import NeoPixel
import time
import random

# ============ SETTINGS ============
W = 8                  # Columns
H = 8                  # Rows
SERPENTINE = False     # True for zigzag-wired panels
BRIGHTNESS = 0.4       # Wokwi draws colors as-is, 0.4 shows the flame clearly
                       # 0.15-0.2 recommended on USB 2.0 (500 mA), use external 5V for brighter
FRAME_MS = 35          # Frame time (~28 FPS)
LONG_PRESS_MS = 900    # Hold time to toggle sound

# ============ HARDWARE ============
matrix = NeoPixel(Pin(2), W * H)
pot = ADC(26)                           # ADC0
button = Pin(14, Pin.IN, Pin.PULL_UP)
buzzer = PWM(Pin(17))
buzzer.duty_u16(0)

# ============ STATE ============
# heat[x][y]: column x, y = 0 is the bottom row; 0 = cold, 255 = hottest
heat = [[0] * H for _ in range(W)]
theme = 0
THEME_NAMES = ["Fire", "Gas", "Magic", "Amethyst"]
sound_on = True


# ============ COLOR PALETTE ============
def heat_color(t):
    # Map heat (0-255) to a color by theme: black -> deep -> bright -> white
    t192 = (t * 191) // 255
    ramp = (t192 & 0x3F) << 2      # 0-252 ramp per band
    if t192 & 0x80:
        r, g, b = 255, 255, ramp   # Hottest: yellow -> white
    elif t192 & 0x40:
        r, g, b = 255, ramp, 0     # Middle: red -> yellow
    else:
        r, g, b = ramp, 0, 0       # Cool: black -> red
    if theme == 1:
        r, b = b, r                # Gas: blue flame
    elif theme == 2:
        r, g = g, r                # Magic: green flame
    elif theme == 3:
        b = max(b, r * 3 // 4)     # Amethyst: purple flame
        g = g // 2
    return (int(r * BRIGHTNESS), int(g * BRIGHTNESS), int(b * BRIGHTNESS))


def pixel_index(x, row):
    # row 0 = top row
    if SERPENTINE and row % 2 == 1:
        return row * W + (W - 1 - x)
    return row * W + x


# ============ FIRE SIMULATION ============
def fire_step(intensity):
    # intensity 0-1: flame height. High = less cooling + more sparks
    cooling = int(115 - 55 * intensity)    # 115 (short) -> 60 (tall)
    sparking = int(70 + 150 * intensity)   # 70 -> 220 (probability)
    max_cool = (cooling * 10) // H + 2

    for x in range(W):
        col = heat[x]
        # Every cell cools a little
        for y in range(H):
            c = col[y] - random.getrandbits(8) % max_cool
            col[y] = c if c > 0 else 0
        # Heat drifts up and diffuses
        for y in range(H - 1, 1, -1):
            col[y] = (col[y - 1] + col[y - 2] + col[y - 2]) // 3
        # Random sparks at the base
        if random.getrandbits(8) < sparking:
            y = random.getrandbits(1)
            col[y] = min(255, col[y] + 160 + random.getrandbits(6))

    # 4) Light blending with neighbor columns: the flame waves more naturally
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


# ============ CRACKLE SOUND ============
def crackle(intensity):
    # Random very short "ticks" = crackling wood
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


# ============ BUTTON ============
btn_state = 1
btn_raw = 1
btn_changed = time.ticks_ms()
press_start = 0
long_done = False


def handle_button():
    # Short press = theme, long press = sound on/off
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
            print("Theme:", THEME_NAMES[theme])
            beep(1200, 30)
    if btn_state == 0 and not long_done and time.ticks_diff(now, press_start) > LONG_PRESS_MS:
        long_done = True
        sound_on = not sound_on
        print("Sound:", "ON" if sound_on else "OFF")
        beep(1600 if sound_on else 500, 80)


# ============ MAIN LOOP ============
print("== BlueGrays · bluegrays.com ==")
print("Pico 8x8 Campfire")
print("Pot = flame height | Short press = theme | Long press = sound")

smooth = pot.read_u16() / 65535
while True:
    start = time.ticks_ms()
    handle_button()

    # Smooth the pot value (jitter should not make the flame jump)
    smooth += (pot.read_u16() / 65535 - smooth) * 0.2
    fire_step(smooth)
    render()
    crackle(smooth)

    # Constant frame rate
    spent = time.ticks_diff(time.ticks_ms(), start)
    if spent < FRAME_MS:
        time.sleep_ms(FRAME_MS - spent)
