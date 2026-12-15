# Raspberry Pi Pico 2 Buton ile 2 LED Bağımsız Kontrol

**[English](#english)** · [Raspberry Pi Pico projeleri](../README.md) · Seviye: Başlangıç

<img src="kapak.webp" alt="Raspberry Pi Pico 2 Buton ile 2 LED Bağımsız Kontrol" width="560">

2 buton, 2 LED, birbirinden tamamen bağımsız! Her buton kendi LED'ini kontrol eder: BTN1'e basınca kırmızı LED, BTN2'ye basınca yeşil LED yanar. İkisine aynı anda basarsan iki LED de yanar (paralel çalışma). Bu projede birden fazla Pin nesnesini birlikte yönetmeyi, Python'ın kısa if-else'i olan ternary operatörü (1 if x else 0) ve GPIO haritasını (GP12/13 LED çıkışı, GP4/5 buton girişi) öğrenirsin.

## Malzemeler

| Parça | Adet |
|---|---|
| Raspberry Pi Pico W | 1 |
| Led | 2 |
| Direnç (220Ω) | 2 |
| Push buton | 2 |
| Breadboard | 1 |
| Jumper Kablo | 8 |

## Devre şeması

<img src="devre.webp" alt="Devre şeması" width="800">

## Kod

[`main.py`](main.py)

Adım adım anlatım ve sorun giderme: [bluegrays.com](https://bluegrays.com/tr/projects/raspberry-pi-pico-2-buton-2-led-bagimsiz-kontrol-gp12-13-gp4-5-d8172) · [Video](https://www.youtube.com/watch?v=4GchcFLR3ig)

---

## English

### Raspberry Pi Pico: Independent Control of 2 LEDs Using 2 Buttons

Level: Beginner

2 buttons, 2 LEDs, completely independent of each other! Each button controls its own LED: press BTN1 and the red LED lights up, press BTN2 and the green one does. Press both at once and both LEDs light up (parallel operation). You'll learn to manage several Pin objects together, the ternary operator, Python's compact if-else (1 if x else 0), and a GPIO map (GP12/13 LED outputs, GP4/5 button inputs).

| Part | Qty |
|---|---|
| Raspberry Pi Pico W | 1 |
| LED | 2 |
| Resistor (220Ω) | 2 |
| Push button | 2 |
| Breadboard | 1 |
| Jumper Cable | 8 |

Code with English comments: [`en/main.py`](en/main.py)

Step-by-step guide and troubleshooting: [bluegrays.com](https://bluegrays.com/en/projects/raspberry-pi-pico-dual-button-dual-led-independent-gp12-13-gp4-5-d8172)
