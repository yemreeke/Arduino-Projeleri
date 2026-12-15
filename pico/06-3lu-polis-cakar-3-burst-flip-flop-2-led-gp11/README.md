# Raspberry Pi Pico 3'lü Polis Çakar (3 Burst Flip-Flop, 2 LED)

**[English](#english)** · [Raspberry Pi Pico projeleri](../README.md) · Seviye: Başlangıç

<img src="kapak.webp" alt="Raspberry Pi Pico 3'lü Polis Çakar (3 Burst Flip-Flop, 2 LED)" width="560">

Polis çakar projesinin ritmik varyasyonu: 3 burst flip-flop! Devre aynı (GP11 kırmızı + GP12 mavi), ama desen farklı: kırmızı LED 3 kere hızlı yanıp söner, sonra mavi 3 kere yanıp söner, sonsuza kadar döner. Bu "burst + geçiş" pattern gerçek polis siren ışığının en tanınmış deseni. Yeni öğrenme: parametreli fonksiyon def burst(led, count, duration_ms), ritim tasarımı, aynı devrede kodla farklı görsel efekt üretme.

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

Adım adım anlatım ve sorun giderme: [bluegrays.com](https://bluegrays.com/tr/projects/raspberry-pi-pico-3lu-polis-cakar-3-burst-flip-flop-2-led-gp11-gp12-d8168) · [Video](https://www.youtube.com/watch?v=xKdFjiLmp3s)

---

## English

### Raspberry Pi Pico 3-Burst Police Flip-Flop (2 LEDs)

Level: Beginner

Rhythmic variation of the police strobe project: 3-burst flip-flop! Same 2-LED circuit (GP11 red + GP12 blue), but a different pattern: red LED flashes 3 times rapidly, then blue flashes 3 times, forever. This "burst + switch" pattern is the most recognizable rhythm of real police siren lights. Learn parametrized function def burst(led, count, duration_ms), rhythm design, and generating different visual effects with code on same circuit.

| Part | Qty |
|---|---|
| Raspberry Pi Pico W | 1 |
| LED | 2 |
| Resistor (220Ω) | 2 |
| Breadboard | 1 |
| Jumper Cable | 5 |

Code with English comments: [`en/main.py`](en/main.py)

Step-by-step guide and troubleshooting: [bluegrays.com](https://bluegrays.com/en/projects/raspberry-pi-pico-3-burst-police-flip-flop-2-led-gp11-gp12-d8168)
