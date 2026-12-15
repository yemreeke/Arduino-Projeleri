# Raspberry Pi Pico Polis Çakar Efekti (Kırmızı + Mavi Strobe)

**[English](#english)** · [Raspberry Pi Pico projeleri](../README.md) · Seviye: Başlangıç

<img src="kapak.webp" alt="Raspberry Pi Pico Polis Çakar Efekti (Kırmızı + Mavi Strobe)" width="560">

Polis aracının çakar tepe lambasını Raspberry Pi Pico ile en basit hâliyle simüle ediyoruz! Kırmızı ve mavi LED sırayla yanar (flip-flop): kırmızı yanarken mavi söner, 0,3 saniye sonra yer değiştirirler ve bu sonsuza kadar sürer. Kod tek bir while True döngüsünde iki adımı doğrudan yazar; hız WAIT_MS sabitiyle ayarlanır.

## Malzemeler

| Parça | Adet |
|---|---|
| Raspberry Pi Pico W | 1 |
| Led | 2 |
| Direnç (220Ω) | 2 |
| Breadboard | 1 |
| Jumper Kablo | 5 |

## Devre şeması

<img src="devre.webp" alt="Devre şeması" width="800">

## Kod

[`main.py`](main.py)

Adım adım anlatım ve sorun giderme: [bluegrays.com](https://bluegrays.com/tr/projects/raspberry-pi-pico-polis-cakar-efekti-kirmizi-mavi-strobe-gp11-gp12-d8166) · [Video](https://www.youtube.com/watch?v=8gqR7_eyH5U)

---

## English

### Raspberry Pi Pico Police Strobe Light Effect (Red + Blue)

Level: Beginner

We simulate a police car's light bar with a Raspberry Pi Pico in its simplest form! The red and blue LEDs take turns (flip-flop): while red is on, blue is off, and they swap every 0.3 seconds, forever. The code writes the two steps directly in a single while True loop; the speed is set with the WAIT_MS constant.

| Part | Qty |
|---|---|
| Raspberry Pi Pico W | 1 |
| LED | 2 |
| Resistor (220Ω) | 2 |
| Breadboard | 1 |
| Jumper Cable | 5 |

Code with English comments: [`en/main.py`](en/main.py)

Step-by-step guide and troubleshooting: [bluegrays.com](https://bluegrays.com/en/projects/raspberry-pi-pico-police-strobe-light-effect-red-blue-gp11-gp12-d8166)
