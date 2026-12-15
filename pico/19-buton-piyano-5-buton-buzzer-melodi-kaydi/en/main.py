# ─────────────────────────────────────────
#   BlueGrays · bluegrays.com
#   Raspberry Pi Pico Button Piano (5 Buttons + Buzzer + Melody Recorder)
# ─────────────────────────────────────────
# Five-button mini piano: DO, RE, MI, FA, SOL. A note plays while its key
# is held. Hold DO for 1 s: recording starts and the notes are stored with
# their timing. Hold DO for 1 s again: recording stops and the melody is
# played back in rhythm.
#
# Pins:
#   GP7  -> DO button (other leg to GND)
#   GP8  -> RE button (other leg to GND)
#   GP9  -> MI button (other leg to GND)
#   GP10 -> FA button (other leg to GND)
#   GP11 -> SOL button (other leg to GND)
#   GP17 -> Buzzer (+), other leg to GND
#   LED  -> Onboard LED: record / play

from machine import Pin, PWM
import time

# ============ SETTINGS ============
NOTE_PINS = (7, 8, 9, 10, 11)
NOTE_NAMES = ("DO", "RE", "MI", "FA", "SOL")
NOTE_HZ = (523, 587, 659, 698, 784)   # C5 D5 E5 F5 G5 (Hz)
VOLUME = 32768         # PWM duty, 32768 = 50%

REC_KEY = 0            # Record key: DO
LONG_PRESS_MS = 1000   # Hold time for record
DEBOUNCE_MS = 20       # Button debounce
MAX_NOTES = 64         # Max notes in a recording
MAX_GAP_MS = 1500      # Longest silence in playback
PLAY_DELAY_MS = 500    # Pause before playback
REC_BLINK_MS = 500     # LED blink while recording
LOOP_MS = 2            # Main loop step

FREE, REC, PLAY = 0, 1, 2   # Modes

# ============ HARDWARE ============
buzzer = PWM(Pin(17))
buzzer.duty_u16(0)
try:
    led = Pin("LED", Pin.OUT)      # onboard LED
except (TypeError, ValueError):
    led = Pin(25, Pin.OUT)         # Older firmware
led.value(0)


class Key:
    # Debounced button; update() returns +1 on press, -1 on release
    def __init__(self, gpio):
        self.pin = Pin(gpio, Pin.IN, Pin.PULL_UP)
        self.raw = 1
        self.stable = 1
        self.changed = time.ticks_ms()
        self.down_at = 0
        self.used = False      # Consumed by a command

    def update(self, now):
        raw = self.pin.value()
        if raw != self.raw:
            self.raw = raw
            self.changed = now
        if raw != self.stable and time.ticks_diff(now, self.changed) >= DEBOUNCE_MS:
            self.stable = raw
            if raw == 0:
                self.down_at = now
                self.used = False
                return 1
            return -1
        return 0

    def held_ms(self, now):
        return time.ticks_diff(now, self.down_at) if self.stable == 0 else 0


keys = [Key(p) for p in NOTE_PINS]


# ============ SOUND ============
def tone(hz):
    buzzer.freq(hz)
    buzzer.duty_u16(VOLUME)


def silence():
    buzzer.duty_u16(0)


def chirp(*steps):
    # Short signal sound: (Hz, ms) pairs; 0 Hz = silence
    for hz, ms in steps:
        if hz:
            tone(hz)
        else:
            silence()
        time.sleep_ms(ms)
    silence()


# ============ STATE ============
mode = FREE
held = []          # Held notes, latest last
rec_notes = []     # Recording: [key, start ms, length ms]
rec_t0 = 0
play_list = []     # Playback: (time ms, key, length ms)
play_index = 0
play_start = 0
play_end = 0
play_sounding = False


def update_sound():
    # The buzzer plays one note: the latest pressed key wins
    if held:
        tone(NOTE_HZ[held[-1]])
    else:
        silence()


def start_recording(now):
    global mode, rec_notes, rec_t0
    mode = REC
    rec_notes = []
    rec_t0 = now
    chirp((880, 70), (0, 40), (1319, 110))       # Rising signal
    print("Recording started (max %d notes)" % MAX_NOTES)


def build_play_list():
    # Sort notes by start, shift the first to 0, shorten long silences
    notes = sorted(rec_notes, key=lambda n: n[1])
    result = []
    t = 0
    for i, (k, start, length) in enumerate(notes):
        if i > 0:
            prev_k, prev_start, prev_len = notes[i - 1]
            t += min(start - prev_start, prev_len + MAX_GAP_MS)
        result.append((t, k, length))
    return result


def stop_recording(now):
    global mode, play_list, play_index, play_start, play_end, play_sounding
    led.value(0)
    chirp((1319, 70), (0, 40), (880, 110))       # Falling signal
    if not rec_notes:
        mode = FREE
        print("Recording is empty")
        chirp((220, 300))
        return
    play_list = build_play_list()
    names = " ".join(NOTE_NAMES[n[1]] for n in play_list)
    print("Recording stopped: %d notes" % len(play_list))
    print("Melody:", names)
    mode = PLAY
    play_index = 0
    play_end = 0
    play_sounding = False
    play_start = time.ticks_add(time.ticks_ms(), PLAY_DELAY_MS)
    print("Playback...")


def finish_playback(message):
    global mode
    mode = FREE
    silence()
    led.value(0)
    print(message)


def update_playback(now):
    # Non-blocking playback: start notes when due, silence them when they end
    global play_index, play_end, play_sounding
    elapsed = time.ticks_diff(now, play_start)
    if elapsed < 0:
        return
    while play_index < len(play_list) and elapsed >= play_list[play_index][0]:
        t, k, length = play_list[play_index]
        tone(NOTE_HZ[k])
        led.value(1)                  # LED lights with the note
        play_end = t + length
        play_sounding = True
        play_index += 1
    if play_sounding and elapsed >= play_end:
        silence()
        led.value(0)
        play_sounding = False
    if not play_sounding and play_index >= len(play_list):
        finish_playback("Done. DO 1 s = new recording")


def on_press(k, now):
    if mode == PLAY:
        # Any key stops the playback
        keys[k].used = True
        finish_playback("Stopped")
        return
    held.append(k)
    update_sound()
    tag = "[REC] " if mode == REC else ""
    print("%sNote: %s (%d Hz)" % (tag, NOTE_NAMES[k], NOTE_HZ[k]))


def on_release(k, now):
    if k in held:
        held.remove(k)
        update_sound()
    if keys[k].used or mode != REC:
        return
    start = time.ticks_diff(keys[k].down_at, rec_t0)
    length = time.ticks_diff(now, keys[k].down_at)
    rec_notes.append([k, start, length])
    if len(rec_notes) >= MAX_NOTES:
        print("Recording full")
        stop_recording(now)


def on_long_press(k, now):
    # Long press on DO: start or stop recording. The held DO note is not recorded.
    keys[k].used = True
    if k in held:
        held.remove(k)
    update_sound()
    if mode == FREE:
        start_recording(now)
    elif mode == REC:
        stop_recording(now)


# ============ MAIN LOOP ============
print("== BlueGrays · bluegrays.com ==")
print("Pico Button Piano")
print("Keys: DO RE MI FA SOL")
print("Hold DO 1 s = start / stop recording + play back")
print("Any key stops the playback")
chirp((NOTE_HZ[0], 90), (NOTE_HZ[2], 90), (NOTE_HZ[4], 90), (1047, 180))   # Startup

while True:
    now = time.ticks_ms()
    for i, key in enumerate(keys):
        event = key.update(now)
        if event == 1:
            on_press(i, now)
        elif event == -1:
            on_release(i, now)

    rec_key = keys[REC_KEY]
    if (mode != PLAY and not rec_key.used
            and rec_key.held_ms(now) >= LONG_PRESS_MS):
        on_long_press(REC_KEY, now)

    if mode == PLAY:
        update_playback(now)
    elif mode == REC:
        # LED blinks while recording
        led.value(1 if (time.ticks_diff(now, rec_t0) // REC_BLINK_MS) % 2 == 0 else 0)

    time.sleep_ms(LOOP_MS)
