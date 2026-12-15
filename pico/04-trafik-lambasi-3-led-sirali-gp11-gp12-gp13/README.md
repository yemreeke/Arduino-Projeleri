# Raspberry Pi Pico Trafik Lambası (3 LED Sıralı)

**[English](#english)** · [Raspberry Pi Pico projeleri](../README.md) · Seviye: Başlangıç

<img src="kapak.webp" alt="Raspberry Pi Pico Trafik Lambası (3 LED Sıralı)" width="560">

Kırmızı, sarı ve yeşil LED'lerle gerçek trafik ışığı mantığını canlandırıyoruz; Pico serisinin 3 LED'e geçen ilk projesi! Yeşil 4 saniye "geç", sarı 1,5 saniye "hazırlan", kırmızı 3 saniye "dur" ve kırmızı+sarı 1 saniye "kalkış" der (Avrupa trafik lambası düzeni). Bu projede fonksiyon tanımlamayı (def all_off()), durum makinesi mantığını ve çoklu GPIO senkronizasyonunu öğreneceksin.

## Malzemeler

| Parça | Adet |
|---|---|
| Raspberry Pi Pico W | 1 |
| Led | 3 |
| Direnç (220Ω) | 3 |
| Breadboard | 1 |
| Jumper Kablo | 7 |

## Devre şeması

<img src="devre.webp" alt="Devre şeması" width="800">

## Kod

[`main.py`](main.py)

Adım adım anlatım ve sorun giderme: [bluegrays.com](https://bluegrays.com/tr/projeler/raspberry-pi-pico-trafik-lambasi-3-led-sirali-gp11-gp12-gp13-d8165) · [Video](https://www.youtube.com/watch?v=VNME2d6h_rQ)

---

## English

### Raspberry Pi Pico Traffic Light Simulator (3 LEDs Sequential)

Level: Beginner

We recreate real traffic light logic with red, yellow and green LEDs, the first Pico project to move up to 3 LEDs! Green says "go" for 4 seconds, yellow "get ready" for 1.5 seconds, red "stop" for 3 seconds, and red+yellow "set off" for 1 second (the European traffic light pattern). You'll learn to define functions (def all_off()), state machine logic and multi-GPIO synchronization.

| Part | Qty |
|---|---|
| Raspberry Pi Pico W | 1 |
| LED | 3 |
| Resistor (220Ω) | 3 |
| Breadboard | 1 |
| Jumper Cable | 7 |

Code with English comments: [`en/main.py`](en/main.py)

Step-by-step guide and troubleshooting: [bluegrays.com](https://bluegrays.com/en/projects/raspberry-pi-pico-traffic-light-3-leds-sequential-gp11-gp12-gp13-d8165)
