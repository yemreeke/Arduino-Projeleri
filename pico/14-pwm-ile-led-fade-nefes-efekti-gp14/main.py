# ─────────────────────────────────────────
#   BlueGrays · bluegrays.com
#   Raspberry Pi Pico PWM ile LED Fade (Nefes Efekti, GP14)
# ─────────────────────────────────────────
# PWM ile LED parlaklığı yavaşça artar ve azalır (nefes efekti). STEP her
# adımdaki parlaklık artışını, STEP_DELAY_MS adımlar arası beklemeyi
# belirler; bir nefes yaklaşık 1.3 sn sürer.
#
# Pinler:
#   GP14 -> Yeşil LED (220 ohm dirençle, katot GND)

from machine import Pin, PWM
from time import sleep_ms

# ============ PWM AYARI ============
led = PWM(Pin(14))
led.freq(1000)          # 1 kHz: göz titremeyi görmez

STEP          = 512     # Parlaklık adımı (0-65535)
STEP_DELAY_MS = 5       # Adım arası bekleme (ms)

# ============ ANA DÖNGÜ ============
while True:
    # Yavaşça yan (0 -> 65535)
    for duty in range(0, 65536, STEP):
        led.duty_u16(duty)
        sleep_ms(STEP_DELAY_MS)

    # Yavaşça son (65535 -> 0)
    for duty in range(65535, -1, -STEP):
        led.duty_u16(duty)
        sleep_ms(STEP_DELAY_MS)
