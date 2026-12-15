# ─────────────────────────────────────────
#   BlueGrays · bluegrays.com
#   Raspberry Pi Pico Buton Debounce Karşılaştırma: IRQ vs Software Polling (GP5 + GP4)
# ─────────────────────────────────────────
# Aynı buton iki yöntemle sayılır ve seri monitörde yan yana yazılır: ham
# polling (zıplamayı yakalar, fazla sayar) ve IRQ + yazılım debounce
# (doğru sayar). Her doğru basışta LED durum değiştirir.
#
# Pinler:
#   GP4 -> Buton (diğer ucu GND)
#   GP5 -> Yeşil LED (220 ohm dirençle)

from machine import Pin
import time

# ============ PİN'LER ============
button = Pin(4, Pin.IN, Pin.PULL_UP)   # Basınca 0
led    = Pin(5, Pin.OUT)

# ============ SAYAÇ'LAR ============
raw_count = 0        # Ham polling, yanlış sayar
debounce_count = 0   # IRQ + debounce, doğru sayar
last_edge = 0        # Son kenar zamanı (basma ya da bırakma)
DEBOUNCE_MS = 50     # Basıştan önce kararlı HIGH süresi (ms)

# ============ KESME FONKSİYONU ============
def button_handler(pin):
    global debounce_count, last_edge
    now = time.ticks_ms()
    # Önceki kenardan bu yana DEBOUNCE_MS geçti mi? (pin o süre boyunca kararlıydı)
    steady = time.ticks_diff(now, last_edge) > DEBOUNCE_MS
    last_edge = now   # Her kenarda, zıplamada da
    # Düşen kenar (pin 0) ve öncesinde kararlı HIGH: gerçek basış
    if pin.value() == 0 and steady:
        debounce_count += 1
        led.toggle()

# ============ IRQ KAYDI ============
# İki kenar da dinlenir: basma (1 -> 0) ve bırakma (0 -> 1)
button.irq(trigger=Pin.IRQ_FALLING | Pin.IRQ_RISING, handler=button_handler)

print("BlueGrays - Buton Debounce Karsilastirma")
print("Butona 10 kere basin, RAW ve IRQ sayilarinin farkini gorun")

# ============ ANA DÖNGÜ ============
# Ham polling ile sayım (zıplamayı yakalar, hatalı sayar)
last_raw = 1
while True:
    cur = button.value()
    if last_raw == 1 and cur == 0:
        raw_count += 1
        print("[RAW]:", raw_count, " | [IRQ]:", debounce_count)
    last_raw = cur
    time.sleep_ms(1)   # Hızlı polling zıplamayı yakalar
