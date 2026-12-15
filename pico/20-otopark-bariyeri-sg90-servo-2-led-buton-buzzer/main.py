# ─────────────────────────────────────────
#   BlueGrays · bluegrays.com
#   Raspberry Pi Pico Otopark Bariyeri (SG90 Servo + 2 LED + Buton + Buzzer)
# ─────────────────────────────────────────
# Butona basınca servo bariyeri yumuşakça kaldırır ve yeşil LED yanar.
# Bariyer 3 sn açık kalır, sonra uyarı bipleri ve yanıp sönen kırmızı LED
# ile yavaşça iner. İnerken butona basılırsa güvenlik için bariyer hemen
# yeniden kalkar.
#
# Pinler:
#   GP28 -> SG90 servo sinyal (turuncu)
#   VBUS -> Servo V+ (kırmızı), GND.8 -> Servo GND (kahverengi)
#   GP4  -> 220 ohm -> Kırmızı LED (katot GND)
#   GP8  -> 220 ohm -> Yeşil LED (katot GND)
#   GP14 -> Buton (diğer ucu GND)
#   GP17 -> Buzzer (+), diğer ucu GND

from machine import Pin, PWM
import time

# ============ AYARLAR ============
DOWN_ANGLE = 90        # Bariyer kapalı: kol yatay
UP_ANGLE = 0           # Bariyer açık: kol dik
OPEN_MOVE_MS = 900     # Kalkma süresi (tam tur)
CLOSE_MOVE_MS = 3000   # İnme süresi; yavaş ve uyarılı
OPEN_TIME_MS = 3000    # Açık kalma süresi
MIN_US = 544           # 0 derece darbe genişliği
MAX_US = 2400          # 180 derece darbe genişliği

WARN_HZ = 1400         # İnerken uyarı bipi
WARN_MS = 150          # Uyarı bip / boşluk süresi
TICK_HZ = 1000         # Açıkken saniye tiki
VOLUME = 32768         # PWM doluluk (0-65535), 32768 = %50
DEBOUNCE_MS = 25       # Buton titreşim süzgeci
LOOP_MS = 5            # Ana döngü adımı

CLOSED, OPENING, OPEN, CLOSING = 0, 1, 2, 3
STATE_NAMES = ("KAPALI", "KALKIYOR", "ACIK", "INIYOR")

# ============ DONANIM ============
servo = PWM(Pin(28))
servo.freq(50)                    # SG90: 50 Hz, 20 ms periyot
led_red = Pin(4, Pin.OUT, value=1)
led_green = Pin(8, Pin.OUT, value=0)
button = Pin(14, Pin.IN, Pin.PULL_UP)
buzzer = PWM(Pin(17))
buzzer.duty_u16(0)


# ============ SERVO ============
def write_angle(deg):
    # Açıyı darbe genişliğine çevir: 0 -> MIN_US, 180 -> MAX_US
    us = MIN_US + (MAX_US - MIN_US) * deg / 180
    servo.duty_ns(int(us * 1000))


angle = DOWN_ANGLE       # Güncel açı
written = -1.0           # Servoya son yazılan açı
move_from = DOWN_ANGLE
move_target = DOWN_ANGLE
move_start = 0
move_ms = 1


def move_to(target, full_ms, now):
    # Kalan yola göre süre: yarıda geri dönen bariyer de aynı hızla hareket eder
    global move_from, move_target, move_start, move_ms
    move_from = angle
    move_target = target
    move_start = now
    travel = abs(target - angle) / abs(DOWN_ANGLE - UP_ANGLE)
    move_ms = max(1, int(full_ms * travel))


def update_servo(now):
    # Yumuşak hareket (smoothstep): yavaş başla, hızlan, yavaş dur. Bitince True.
    global angle, written
    t = time.ticks_diff(now, move_start) / move_ms
    if t > 1:
        t = 1
    eased = t * t * (3 - 2 * t)
    angle = move_from + (move_target - move_from) * eased
    if abs(angle - written) >= 0.5 or t == 1:
        write_angle(angle)
        written = angle
    return t >= 1


# ============ SES ============
signal = []              # Sırada bekleyen sinyal adımları (Hz, ms)
signal_end = 0
current_hz = 0


def set_tone(hz):
    global current_hz
    if hz == current_hz:
        return
    if hz:
        buzzer.freq(hz)
        buzzer.duty_u16(VOLUME)
    else:
        buzzer.duty_u16(0)
    current_hz = hz


def play(*steps):
    # Bloklamayan sinyal: (Hz, ms) adımları ana döngüde çalınır; 0 Hz = sessizlik
    global signal, signal_end
    signal = list(steps)
    signal_end = time.ticks_ms()


def update_sound(now):
    global signal_end
    if time.ticks_diff(now, signal_end) < 0:
        return                           # Sinyal adımı sürüyor
    if signal:
        hz, ms = signal.pop(0)
        set_tone(hz)
        signal_end = time.ticks_add(now, ms)
    elif state == CLOSING:
        set_tone(WARN_HZ if warn_phase(now) else 0)
    else:
        set_tone(0)


def warn_phase(now):
    # İnerken bip ve kırmızı LED aynı ritimde yanar
    return (time.ticks_diff(now, move_start) // WARN_MS) % 2 == 0


# ============ BUTON ============
btn_raw = 1
btn_stable = 1
btn_changed = 0


def button_pressed(now):
    # Titreşim süzgeçli; yalnız basma anında True
    global btn_raw, btn_stable, btn_changed
    raw = button.value()
    if raw != btn_raw:
        btn_raw = raw
        btn_changed = now
    if raw != btn_stable and time.ticks_diff(now, btn_changed) >= DEBOUNCE_MS:
        btn_stable = raw
        return raw == 0
    return False


# ============ DURUM MAKİNESİ ============
state = CLOSED
open_until = 0
last_tick = 0
vehicles = 0


def set_state(new_state):
    global state
    state = new_state
    print("Durum:", STATE_NAMES[state])


def on_button(now):
    global vehicles, open_until, last_tick
    if state == CLOSED:
        vehicles += 1
        print("Arac #%d" % vehicles)
        move_to(UP_ANGLE, OPEN_MOVE_MS, now)
        set_state(OPENING)
        play((880, 70), (0, 30), (1175, 90))
    elif state == OPEN:
        # Araç hala geçiyor: süreyi baştan başlat
        open_until = time.ticks_add(now, OPEN_TIME_MS)
        last_tick = OPEN_TIME_MS // 1000
        print("Sure uzatildi: %d sn" % (OPEN_TIME_MS // 1000))
        play((1175, 60))
    elif state == CLOSING:
        # Güvenlik: inen bariyer hemen yeniden kalkar
        print("Guvenlik! Bariyer tekrar kalkiyor")
        move_to(UP_ANGLE, OPEN_MOVE_MS, now)
        set_state(OPENING)
        play((1800, 60), (0, 40), (1800, 60), (0, 40), (1800, 60))


def update_state(now):
    global open_until, last_tick
    if state == OPENING:
        if update_servo(now):
            open_until = time.ticks_add(now, OPEN_TIME_MS)
            last_tick = OPEN_TIME_MS // 1000
            set_state(OPEN)
    elif state == OPEN:
        left_ms = time.ticks_diff(open_until, now)
        # Her saniye kısa tik: 3, 2, 1
        left_s = (left_ms + 999) // 1000
        if 0 < left_s < last_tick:
            last_tick = left_s
            play((TICK_HZ, 25))
        if left_ms <= 0:
            move_to(DOWN_ANGLE, CLOSE_MOVE_MS, now)
            set_state(CLOSING)
    elif state == CLOSING:
        if update_servo(now):
            set_state(CLOSED)
            print("Gecen arac: %d" % vehicles)

    # LED'ler: açıkken yeşil, kapalıyken kırmızı, inerken kırmızı yanıp söner
    led_green.value(1 if state in (OPENING, OPEN) else 0)
    if state == CLOSING:
        led_red.value(1 if warn_phase(now) else 0)
    else:
        led_red.value(1 if state == CLOSED else 0)


# ============ ANA DÖNGÜ ============
print("== BlueGrays · bluegrays.com ==")
print("Pico Otopark Bariyeri")
print("Butona bas: bariyer kalkar, %d sn sonra iner" % (OPEN_TIME_MS // 1000))
print("Acikken tekrar bas: sayac %d sn'den yeniden baslar" % (OPEN_TIME_MS // 1000))
write_angle(DOWN_ANGLE)          # Açılışta bariyer kapalı
written = DOWN_ANGLE
play((880, 100))
print("Durum:", STATE_NAMES[state])

while True:
    now = time.ticks_ms()
    if button_pressed(now):
        on_button(now)
    update_state(now)
    update_sound(now)
    time.sleep_ms(LOOP_MS)
