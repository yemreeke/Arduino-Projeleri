# Raspberry Pi Pico İkili Saat (6 LED + Buton)

**[English](#english)** · [Raspberry Pi Pico projeleri](../README.md) · Seviye: Başlangıç

<img src="kapak.webp" alt="Raspberry Pi Pico İkili Saat (6 LED + Buton)" width="560">

Bu saat rakam kullanmıyor! Raspberry Pi Pico ile saati ikili (binary) sayılarla gösteren bir saat yapıyoruz. 6 LED 32-16-8-4-2-1 basamaklarıdır; yanan LED'leri toplayınca saniye, dakika ya da saat okunur. Tek bir buton alanlar arasında geçer ve saati ayarlar, her saat başında LED'lerde ışık turu döner.

## Malzemeler

| Parça | Adet |
|---|---|
| Raspberry Pi Pico W | 1 |
| Led | 6 |
| Direnç (220Ω) | 6 |
| Push buton | 1 |
| Breadboard | 1 |
| Jumper Kablo | 20 |

## Devre şeması

<img src="devre.webp" alt="Devre şeması" width="800">

## Kod

[`main.py`](main.py)

Adım adım anlatım ve sorun giderme: [bluegrays.com](https://bluegrays.com/tr/projeler/raspberry-pi-pico-ikili-saat-6-led-buton-d8224) · [Video](https://www.youtube.com/watch?v=jtPGnbMQ8-Y)

---

## English

### Raspberry Pi Pico Binary Clock (6 LEDs + Button)

Level: Beginner

This clock has no digits! We are building a clock with a Raspberry Pi Pico that shows the time in binary. The 6 LEDs are the 32-16-8-4-2-1 places; add up the lit ones and you read the seconds, minutes or hours. A single button switches fields and sets the time, and a light sweep runs across the LEDs every full hour.

| Part | Qty |
|---|---|
| Raspberry Pi Pico W | 1 |
| LED | 6 |
| Resistor (220Ω) | 6 |
| Push button | 1 |
| Breadboard | 1 |
| Jumper Cable | 20 |

Code with English comments: [`en/main.py`](en/main.py)

Step-by-step guide and troubleshooting: [bluegrays.com](https://bluegrays.com/en/projects/raspberry-pi-pico-binary-clock-6-leds-button-d8224)
