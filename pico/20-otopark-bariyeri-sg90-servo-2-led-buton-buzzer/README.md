# Raspberry Pi Pico Otopark Bariyeri (SG90 Servo + 2 LED + Buton + Buzzer)

**[English](#english)** · [Raspberry Pi Pico projeleri](../README.md) · Seviye: Başlangıç

<img src="kapak.webp" alt="Raspberry Pi Pico Otopark Bariyeri (SG90 Servo + 2 LED + Buton + Buzzer)" width="560">

Site girişlerindeki kollu bariyerin küçük modeli! Raspberry Pi Pico, butona basınca SG90 servo ile bariyer kolunu yumuşakça kaldırır, yeşil LED yanar. Kol 3 saniye açık kalır, sonra yanıp sönen kırmızı LED ve buzzer uyarılarıyla yavaşça iner. İnerken butona basılırsa güvenlik için kol hemen geri kalkar. Servo kontrolü, durum makinesi ve bloklamayan zamanlama tek projede.

## Malzemeler

| Parça | Adet |
|---|---|
| Raspberry Pi Pico W | 1 |
| SG90 Servo Motor | 1 |
| Led | 2 |
| Direnç (220Ω) | 2 |
| Push buton | 1 |
| Buzzer | 1 |
| Breadboard | 1 |
| Jumper Kablo | 13 |

## Devre şeması

<img src="devre.webp" alt="Devre şeması" width="800">

## Kod

[`main.py`](main.py)

Adım adım anlatım ve sorun giderme: [bluegrays.com](https://bluegrays.com/tr/projects/raspberry-pi-pico-otopark-bariyeri-sg90-servo-2-led-buton-buzzer-d8188) · [Video](https://www.youtube.com/watch?v=W478JgInqcs)

---

## English

### Raspberry Pi Pico Parking Barrier (SG90 Servo + 2 LEDs + Button + Buzzer)

Level: Beginner

A small model of the boom barrier at a car park entrance! Press the button and the Raspberry Pi Pico raises the arm smoothly with an SG90 servo as the green LED comes on. It stays open for 3 seconds, then lowers slowly with a flashing red LED and warning beeps from the buzzer. Press again while it is lowering and the arm rises at once for safety. Servo control, a state machine and non-blocking timing in one project.

| Part | Qty |
|---|---|
| Raspberry Pi Pico W | 1 |
| SG90 Servo Motor | 1 |
| LED | 2 |
| Resistor (220Ω) | 2 |
| Push button | 1 |
| Buzzer | 1 |
| Breadboard | 1 |
| Jumper Cable | 13 |

Code with English comments: [`en/main.py`](en/main.py)

Step-by-step guide and troubleshooting: [bluegrays.com](https://bluegrays.com/en/projects/raspberry-pi-pico-parking-barrier-sg90-servo-2-leds-button-buzzer-d8188)
