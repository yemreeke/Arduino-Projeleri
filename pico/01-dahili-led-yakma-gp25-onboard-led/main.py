# ─────────────────────────────────────────
#   BlueGrays · bluegrays.com
#   Raspberry Pi Pico Dahili LED Yakma (Pico ve Pico W)
# ─────────────────────────────────────────
# Pico'nun üzerindeki dahili LED'i 0.5 sn aralıklarla yakıp söndürür;
# klasik "Hello World" projesi. Harici bileşen yok, Pico ve USB kablosu
# yeterli. Kod hem Pico'da hem Pico W'de çalışır.
#
# Pinler:
#   LED  -> Dahili LED (kart üzerinde)

from machine import Pin
import time

# ============ PIN / PIN ============
# Pin numarası yerine "LED" adı: Pico'da da Pico W'de de karttaki LED'i bulur (Pico W'de bu LED
# Wi-Fi çipine bağlıdır, numaralı bir GP pini yoktur).
LED_PIN = "LED"                 # Dahili LED
led = Pin(LED_PIN, Pin.OUT)

print("== BlueGrays: Pico Dahili LED Blink ==")
print("LED pin: LED (Pico / Pico W)")
print("Her 500ms'de LED yakip sonuyor")

# ============ ANA DÖNGÜ ============
while True:
    led.on()                    # LED'i yak
    print("[LED] ACIK")
    time.sleep(0.5)

    led.off()                   # LED'i söndür
    print("[LED] KAPALI")
    time.sleep(0.5)
