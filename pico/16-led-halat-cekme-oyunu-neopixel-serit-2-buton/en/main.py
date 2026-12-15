# ─────────────────────────────────────────
#   BlueGrays · bluegrays.com
#   Raspberry Pi Pico LED Tug of War Game (NeoPixel Strip + 2 Buttons + Buzzer)
# ─────────────────────────────────────────
# Two-player button duel. Every press pushes your color one step along the
# strip; the first to reach the far end wins the round, first to 3 rounds
# wins the match. Pressing early during the countdown costs you 2 steps.
#
# Pins:
#   GP2  -> strip DIN
#   GP14 -> Player 1 button (RED), diger ucu GND
#   GP16 -> Player 2 button (BLUE), diger ucu GND
#   GP15 -> Buzzer (+)

from machine import Pin, PWM
from neopixel import NeoPixel
import time
import math

# ============ SETTINGS ============
NUM_LEDS = 30          # LEDs on the strip
BRIGHTNESS = 0.6       # ~0.4 A with colours, fine for USB
WIN_ROUNDS = 3         # Rounds to win the match
FALSE_START_STEPS = 2  # False start penalty
SOUND_ON = True        # Sound effects

RED = (255, 0, 0)      # Player 1
BLUE = (0, 60, 255)    # Player 2

# Knot = number of red LEDs (the border between colors). Both players need the same number of steps.
START = NUM_LEDS // 2                   # Starting border
GOAL = min(START, NUM_LEDS - START)     # Steps needed to win

# ============ HARDWARE ============
strip = NeoPixel(Pin(2), NUM_LEDS)
btn1 = Pin(14, Pin.IN, Pin.PULL_UP)   # Player 1
btn2 = Pin(16, Pin.IN, Pin.PULL_UP)   # Player 2
buzzer = PWM(Pin(15))
buzzer.duty_u16(0)


# ============ SOUND ============
class Sound:
    """
    Non-blocking note player: the game keeps reading buttons while sound plays
    """

    def __init__(self, pwm):
        self.pwm = pwm
        self.queue = []
        self.until = 0

    def play(self, notes):
        # notes = [(frequency, ms), ...], frequency 0 = rest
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


# ============ BUTTON ============
class Button:
    """
    Catches new presses with a 15 ms debounce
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
        # Forget stale presses (a button held between rounds is not penalized)
        self.state = self.raw = self.pin.value()
        self.changed = time.ticks_ms()


b1 = Button(btn1)
b2 = Button(btn2)


# ============ DRAWING HELPERS ============
def dim(color, k=1.0):
    # Scale a color by global brightness and k
    s = BRIGHTNESS * k
    return (int(color[0] * s), int(color[1] * s), int(color[2] * s))


def fill(color, k=1.0):
    c = dim(color, k)
    for i in range(NUM_LEDS):
        strip[i] = c
    strip.write()


def draw_rope(knot):
    # `knot` LEDs are red (left), the rest blue (right); 2 LEDs on each side of the border form the
    # bright "knot"
    for i in range(NUM_LEDS):
        if i < knot:
            k = 1.0 if knot - i <= 2 else 0.45   # LEDs near the knot are brighter
            strip[i] = dim(RED, k)
        else:
            k = 1.0 if i - knot < 2 else 0.45
            strip[i] = dim(BLUE, k)
    strip.write()


def wheel(pos):
    # Convert 0-255 to a rainbow color
    pos %= 256
    if pos < 85:
        return (255 - pos * 3, pos * 3, 0)
    if pos < 170:
        pos -= 85
        return (0, 255 - pos * 3, pos * 3)
    pos -= 170
    return (pos * 3, 0, 255 - pos * 3)


def wait_ms(ms):
    # Wait while keeping the sound running
    end = time.ticks_add(time.ticks_ms(), ms)
    while time.ticks_diff(end, time.ticks_ms()) > 0:
        sound.update()
        time.sleep_ms(5)


# ============ GAME PHASES ============
def attract():
    # Waiting: both colors breathe, any button starts the game
    print("Press a button to start")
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
                strip[i] = dim(BLUE, 1.25 - k)   # Breathes in opposite phase
        strip.write()
        if b1.pressed() or b2.pressed():
            return
        time.sleep_ms(15)


def countdown():
    # 3-2-1 countdown; early presses are penalized. Returns the starting knot
    knot = START
    b1.sync()
    b2.sync()
    colors = [(255, 0, 0), (255, 150, 0), (0, 255, 0)]   # Red, yellow, green
    for step in range(3):
        fill(colors[step], 0.6)
        if step == 2:
            sound.play([(1200, 200)])   # GO!
            break
        sound.play([(600, 150)])
        end = time.ticks_add(time.ticks_ms(), 800)
        while time.ticks_diff(end, time.ticks_ms()) > 0:
            sound.update()
            if b1.pressed():
                knot -= FALSE_START_STEPS
                print("Player 1 false start!")
                sound.play([(150, 200)])
            if b2.pressed():
                knot += FALSE_START_STEPS
                print("Player 2 false start!")
                sound.play([(150, 200)])
            time.sleep_ms(5)
    # Penalties must not push the knot to an end
    return max(START - GOAL + 2, min(START + GOAL - 2, knot))


def play_round(knot):
    # Button duel; returns the winner (1 or 2) when the knot reaches an end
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
            if knot >= START + GOAL:   # Strip fully red
                return 1
            if knot <= START - GOAL:   # Strip fully blue
                return 2
            draw_rope(knot)
        time.sleep_ms(1)


def celebrate_round(winner, scores):
    # Winner color flashes 3 times, then the score dots are shown
    color = RED if winner == 1 else BLUE
    print("Round winner: Player", winner, "| Score:", scores[0], "-", scores[1])
    sound.play([(523, 120), (659, 120), (784, 120), (1047, 300)])
    for _ in range(3):
        fill(color)
        wait_ms(180)
        fill((0, 0, 0))
        wait_ms(120)
    # Score: red dots from the left, blue dots from the right
    for i in range(NUM_LEDS):
        strip[i] = (0, 0, 0)
    for s in range(scores[0]):
        strip[s * 2] = dim(RED)
    for s in range(scores[1]):
        strip[NUM_LEDS - 1 - s * 2] = dim(BLUE)
    strip.write()
    wait_ms(1800)


def celebrate_match(winner):
    # End of match: rainbow wave and victory tune
    print("MATCH WINNER: Player", winner)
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


# ============ MAIN LOOP ============
print("== BlueGrays · bluegrays.com ==")
print("Pico LED Tug of War")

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
