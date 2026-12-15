# ─────────────────────────────────────────
#   BlueGrays · bluegrays.com
#   Raspberry Pi Pico Buton Piyano (5 Buton + Buzzer + Melodi Kaydı)
# ─────────────────────────────────────────
# Beş butonlu mini piyano: DO, RE, MI, FA, SOL. Tuş basılı kaldıkça nota
# çalar. DO tuşunu 1 sn basılı tut: kayıt başlar, çalınan notalar
# süreleriyle saklanır. DO'yu tekrar 1 sn basılı tut: kayıt biter ve
# melodi aynı ritimle geri çalınır.
#
# Pinler:
#   GP7  -> DO butonu (diğer ucu GND)
#   GP8  -> RE butonu (diğer ucu GND)
#   GP9  -> MI butonu (diğer ucu GND)
#   GP10 -> FA butonu (diğer ucu GND)
#   GP11 -> SOL butonu (diğer ucu GND)
#   GP17 -> Buzzer (+), diğer ucu GND
#   LED  -> Kart üstü LED (GP25): kayıt / çalma göstergesi

from machine import Pin, PWM
import time

# ============ AYARLAR ============
NOTE_PINS = (7, 8, 9, 10, 11)
NOTE_NAMES = ("DO", "RE", "MI", "FA", "SOL")
NOTE_HZ = (523, 587, 659, 698, 784)   # C5 D5 E5 F5 G5 (Hz)
VOLUME = 32768         # PWM doluluk (0-65535), 32768 = %50

REC_KEY = 0            # Kayıt tuşu: DO
LONG_PRESS_MS = 1000   # Kayıt için basılı tutma süresi
DEBOUNCE_MS = 20       # Buton titreşim süzgeci
MAX_NOTES = 64         # Kayıttaki en fazla nota
MAX_GAP_MS = 1500      # Geri çalmada en uzun sessizlik
PLAY_DELAY_MS = 500    # Kayıt bitince çalmadan önce bekleme
REC_BLINK_MS = 500     # Kayıtta LED yanıp sönme
LOOP_MS = 2            # Ana döngü adımı

FREE, REC, PLAY = 0, 1, 2   # Modlar

# ============ DONANIM ============
buzzer = PWM(Pin(17))
buzzer.duty_u16(0)
try:
    led = Pin("LED", Pin.OUT)      # Pico ve Pico W kart üstü LED
except (TypeError, ValueError):
    led = Pin(25, Pin.OUT)         # Eski firmware
led.value(0)


class Key:
    # Titreşim süzgeçli buton; update() basınca +1, bırakınca -1 döndürür
    def __init__(self, gpio):
        self.pin = Pin(gpio, Pin.IN, Pin.PULL_UP)
        self.raw = 1
        self.stable = 1
        self.changed = time.ticks_ms()
        self.down_at = 0
        self.used = False      # Uzun basış ya da durdurma için kullanıldı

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


# ============ SES ============
def tone(hz):
    buzzer.freq(hz)
    buzzer.duty_u16(VOLUME)


def silence():
    buzzer.duty_u16(0)


def chirp(*steps):
    # Kısa sinyal sesi: (Hz, ms) çiftleri; 0 Hz = sessizlik
    for hz, ms in steps:
        if hz:
            tone(hz)
        else:
            silence()
        time.sleep_ms(ms)
    silence()


# ============ DURUM ============
mode = FREE
held = []          # Basılı notalar, son basılan en sonda
rec_notes = []     # Kayıt: [tuş, başlangıç ms, süre ms]
rec_t0 = 0
play_list = []     # Çalma listesi: (zaman ms, tuş, süre ms)
play_index = 0
play_start = 0
play_end = 0
play_sounding = False


def update_sound():
    # Buzzer tek nota çalar: en son basılan tuş kazanır
    if held:
        tone(NOTE_HZ[held[-1]])
    else:
        silence()


def start_recording(now):
    global mode, rec_notes, rec_t0
    mode = REC
    rec_notes = []
    rec_t0 = now
    chirp((880, 70), (0, 40), (1319, 110))       # Yükselen sinyal
    print("Kayit basladi (en fazla %d nota)" % MAX_NOTES)


def build_play_list():
    # Notaları başlangıca göre sırala, ilk notayı 0'a çek, uzun sessizlikleri kısalt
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
    chirp((1319, 70), (0, 40), (880, 110))       # Alçalan sinyal
    if not rec_notes:
        mode = FREE
        print("Kayit bos")
        chirp((220, 300))
        return
    play_list = build_play_list()
    names = " ".join(NOTE_NAMES[n[1]] for n in play_list)
    print("Kayit bitti: %d nota" % len(play_list))
    print("Melodi:", names)
    mode = PLAY
    play_index = 0
    play_end = 0
    play_sounding = False
    play_start = time.ticks_add(time.ticks_ms(), PLAY_DELAY_MS)
    print("Geri calma...")


def finish_playback(message):
    global mode
    mode = FREE
    silence()
    led.value(0)
    print(message)


def update_playback(now):
    # Bloklamayan geri çalma: zamanı gelen notayı başlat, süresi dolanı sustur
    global play_index, play_end, play_sounding
    elapsed = time.ticks_diff(now, play_start)
    if elapsed < 0:
        return
    while play_index < len(play_list) and elapsed >= play_list[play_index][0]:
        t, k, length = play_list[play_index]
        tone(NOTE_HZ[k])
        led.value(1)                  # LED notayla yanar
        play_end = t + length
        play_sounding = True
        play_index += 1
    if play_sounding and elapsed >= play_end:
        silence()
        led.value(0)
        play_sounding = False
    if not play_sounding and play_index >= len(play_list):
        finish_playback("Bitti. DO 1 sn = yeni kayit")


def on_press(k, now):
    if mode == PLAY:
        # Çalarken herhangi bir tuş çalmayı durdurur
        keys[k].used = True
        finish_playback("Durduruldu")
        return
    held.append(k)
    update_sound()
    tag = "[REC] " if mode == REC else ""
    print("%sNota: %s (%d Hz)" % (tag, NOTE_NAMES[k], NOTE_HZ[k]))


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
        print("Kayit dolu")
        stop_recording(now)


def on_long_press(k, now):
    # DO uzun basış: kayıt başlat ya da bitir. Basılı DO notası kayda girmez.
    keys[k].used = True
    if k in held:
        held.remove(k)
    update_sound()
    if mode == FREE:
        start_recording(now)
    elif mode == REC:
        stop_recording(now)


# ============ ANA DÖNGÜ ============
print("== BlueGrays · bluegrays.com ==")
print("Pico Buton Piyano")
print("Tuslar: DO RE MI FA SOL")
print("DO 1 sn basili = kayit baslat / bitir + geri cal")
print("Herhangi bir tus geri calmayi durdurur")
chirp((NOTE_HZ[0], 90), (NOTE_HZ[2], 90), (NOTE_HZ[4], 90), (1047, 180))   # Açılış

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
        # Kayıtta LED yanıp söner
        led.value(1 if (time.ticks_diff(now, rec_t0) // REC_BLINK_MS) % 2 == 0 else 0)

    time.sleep_ms(LOOP_MS)
