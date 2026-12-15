# ─────────────────────────────────────────
#   BlueGrays · bluegrays.com
#   Raspberry Pi Pico Park Sensörü (HC-SR04 + 3 LED + Buzzer)
# ─────────────────────────────────────────
# Araç park sensörü. HC-SR04 engele olan mesafeyi ölçer; engel yaklaştıkça
# yeşil, sarı ve kırmızı LED sırayla yanar, buzzer bip sesi hızlanır. Çok
# yakında ses sürekli olur ve kırmızı LED yanıp söner. Mesafe seri
# monitörde cm.
#
# Pinler:
#   GP27 -> HC-SR04 TRIG
#   GP26 -> HC-SR04 ECHO (gerçek devrede 1k + 2k bölücü)
#   VBUS -> HC-SR04 VCC (5V), GND.6 -> HC-SR04 GND
#   GP4  -> 220 ohm -> Kırmızı LED (katot GND)
#   GP8  -> 220 ohm -> Sarı LED (katot GND)
#   GP12 -> 220 ohm -> Yeşil LED (katot GND)
#   GP17 -> Buzzer (+), diğer ucu GND

from machine import Pin, PWM, time_pulse_us
import time

# ============ AYARLAR ============
GREEN_CM = 100         # Bu mesafede yeşil yanar, bip başlar
YELLOW_CM = 50         # Sarı da yanar
RED_CM = 25            # Kırmızı da yanar
STOP_CM = 10           # Sürekli ses + yanıp sönen kırmızı

BEEP_MS = 60           # Tek bip süresi
SLOW_GAP_MS = 700      # GREEN_CM'de iki bip arası
FAST_GAP_MS = 50       # STOP_CM'ye yakın bip arası
VOLUME = 32768         # PWM doluluk (0-65535), 32768 = %50
FLASH_MS = 120         # DUR bölgesinde kırmızı yanıp sönme

MEASURE_MS = 60        # Ölçüm aralığı; HC-SR04 için en az 60 ms
PRINT_MS = 250         # Seri monitöre yazma aralığı
ECHO_TIMEOUT_US = 12000  # ~2 m'den uzak = engel yok
SOUND_CM_PER_US = 0.0343  # Ses hızı (20 C)
LOOP_MS = 5            # Ana döngü adımı

# Bölgeler yakından uzağa: (ad, üst sınır cm, (yeşil, sarı, kırmızı), ton Hz)
ZONES = (
    ("DUR", STOP_CM, (1, 1, 1), 1900),
    ("KIRMIZI", RED_CM, (1, 1, 1), 1900),
    ("SARI", YELLOW_CM, (1, 1, 0), 1500),
    ("YESIL", GREEN_CM, (1, 0, 0), 1200),
)
CLEAR = len(ZONES)     # Engel yok bölgesi
STOP = 0               # DUR bölgesinin sırası

# ============ DONANIM ============
trig = Pin(27, Pin.OUT, value=0)
echo = Pin(26, Pin.IN)
led_green = Pin(12, Pin.OUT, value=0)
led_yellow = Pin(8, Pin.OUT, value=0)
led_red = Pin(4, Pin.OUT, value=0)
buzzer = PWM(Pin(17))
buzzer.duty_u16(0)


# ============ ÖLÇÜM ============
def measure_cm():
    # 10 us TRIG darbesi gönder, ECHO'nun HIGH kaldığı süreyi ölç
    trig.value(0)
    time.sleep_us(2)
    trig.value(1)
    time.sleep_us(10)
    trig.value(0)
    pulse = time_pulse_us(echo, 1, ECHO_TIMEOUT_US)
    if pulse < 0:
        return None    # Yansıma yok ya da çok uzak
    # Ses gidip dönüyor, bu yüzden yolun yarısı
    return pulse * SOUND_CM_PER_US / 2


def median3(values):
    # Son 3 ölçümün ortancası: tek hatalı okuma LED'leri titretmez
    a, b, c = values
    return max(min(a, b), min(max(a, b), c))


def zone_of(dist):
    if dist is None:
        return CLEAR
    for i, zone in enumerate(ZONES):
        if dist <= zone[1]:
            return i
    return CLEAR


def beep_gap_ms(dist):
    # Mesafe STOP_CM -> GREEN_CM arasında bip aralığı FAST -> SLOW doğrusal büyür
    ratio = (dist - STOP_CM) / (GREEN_CM - STOP_CM)
    ratio = min(1.0, max(0.0, ratio))
    return int(FAST_GAP_MS + ratio * (SLOW_GAP_MS - FAST_GAP_MS))


# ============ SES ============
tone_on = False
tone_hz = 0


def tone(hz):
    # Aynı ton zaten çalıyorsa PWM'e dokunma
    global tone_on, tone_hz
    if tone_on and tone_hz == hz:
        return
    buzzer.freq(hz)
    buzzer.duty_u16(VOLUME)
    tone_on = True
    tone_hz = hz


def silence():
    global tone_on
    if tone_on:
        buzzer.duty_u16(0)
        tone_on = False


def set_leds(green, yellow, red):
    led_green.value(green)
    led_yellow.value(yellow)
    led_red.value(red)


def self_test():
    # Açılışta LED'ler ve buzzer kısa test: yeşil -> sarı -> kırmızı
    for leds, hz in (((1, 0, 0), 1200), ((1, 1, 0), 1500), ((1, 1, 1), 1900)):
        set_leds(*leds)
        tone(hz)
        time.sleep_ms(90)
        silence()
        time.sleep_ms(160)
    set_leds(0, 0, 0)


# ============ ANA DÖNGÜ ============
print("== BlueGrays · bluegrays.com ==")
print("Pico Park Sensoru")
print("Yesil <= %d cm, sari <= %d cm, kirmizi <= %d cm, surekli ses <= %d cm"
      % (GREEN_CM, YELLOW_CM, RED_CM, STOP_CM))
print("Bip: %d cm'de baslar, %d cm ve %d cm'de tizlesir, %d cm'de surekli"
      % (GREEN_CM, YELLOW_CM, RED_CM, STOP_CM))
self_test()

FAR = 999.0                       # Engel yok için yer tutucu
history = [FAR, FAR, FAR]         # Son 3 ölçüm
distance = None                   # Süzülmüş mesafe (cm)
zone = CLEAR
last_zone = -1
now = time.ticks_ms()
next_measure = now
next_print = now
last_beep = time.ticks_add(now, -10000)   # İlk bip hemen çalsın
beep_end = now

while True:
    now = time.ticks_ms()

    # 1) Ölçüm: her MEASURE_MS'de bir, ortanca süzgeçle
    if time.ticks_diff(now, next_measure) >= 0:
        next_measure = time.ticks_add(now, MEASURE_MS)
        reading = measure_cm()
        history = history[1:] + [reading if reading is not None else FAR]
        filtered = median3(history)
        distance = None if filtered >= FAR else filtered
        zone = zone_of(distance)
        if zone != last_zone:
            name = "ENGEL YOK" if zone == CLEAR else ZONES[zone][0]
            print("Bolge ->", name)
            last_zone = zone

    # 2) LED'ler: çubuk gösterge, DUR bölgesinde kırmızı yanıp söner
    if zone == CLEAR:
        set_leds(0, 0, 0)
    elif zone == STOP:
        flash_on = (now // FLASH_MS) % 2 == 0
        set_leds(1, 1, 1 if flash_on else 0)
    else:
        set_leds(*ZONES[zone][2])

    # 3) Ses: bloklamayan bip zamanlayıcısı
    if zone == CLEAR:
        silence()
    elif zone == STOP:
        tone(ZONES[STOP][3])          # Çok yakın: sürekli ses
    else:
        if tone_on and time.ticks_diff(now, beep_end) >= 0:
            silence()
        # Aralık her turda yeniden hesaplanır: engel yaklaşınca sonraki bip hemen hızlanır
        period = BEEP_MS + beep_gap_ms(distance)
        if not tone_on and time.ticks_diff(now, last_beep) >= period:
            tone(ZONES[zone][3])
            last_beep = now
            beep_end = time.ticks_add(now, BEEP_MS)

    # 4) Seri monitör: mesafe cm olarak
    if time.ticks_diff(now, next_print) >= 0:
        next_print = time.ticks_add(now, PRINT_MS)
        if distance is None:
            print("Mesafe: --- (engel yok)")
        else:
            print("Mesafe: %5.1f cm" % distance)

    time.sleep_ms(LOOP_MS)
