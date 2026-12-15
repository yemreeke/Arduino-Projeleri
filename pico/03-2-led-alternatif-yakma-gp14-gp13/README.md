# Raspberry Pi Pico 2 LED Alternatif Yakma (Blink-Flip Pattern)

**[English](#english)** · [Raspberry Pi Pico projeleri](../README.md) · Seviye: Başlangıç

<img src="kapak.webp" alt="Raspberry Pi Pico 2 LED Alternatif Yakma (Blink-Flip Pattern)" width="560">

Pico'nun tek LED'inden sonraki adım: iki LED'i sırayla yakıp söndüren klasik flip-flop animasyonu. Bir LED sönerken diğeri yanıyor; çoklu GPIO yönetiminin en temel örneği. Bu projede iki farklı renkte LED (kırmızı GP14, yeşil GP13) her 500 ms'de yer değiştiriyor. MicroPython'un Pin.toggle() metoduyla kod çok kısa ve okunaklı.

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

Adım adım anlatım ve sorun giderme: [bluegrays.com](https://bluegrays.com/tr/projeler/raspberry-pi-pico-2-led-alternatif-yakma-gp14-gp13-d8164) · [Video](https://www.youtube.com/watch?v=_kGOXLHJEvw)

---

## English

### Raspberry Pi Pico Alternating Two LEDs (Blink-Flip Pattern)

Level: Beginner

The next step after the Pico's single LED: the classic flip-flop animation, with two LEDs blinking in turn. One LED turns off as the other turns on, the most basic example of handling multiple GPIOs. Two LEDs of different colors (red on GP14, green on GP13) swap every 500 ms. With MicroPython's Pin.toggle() method, the code stays short and readable.

| Part | Qty |
|---|---|
| Raspberry Pi Pico W | 1 |
| LED | 2 |
| Resistor (220Ω) | 2 |
| Breadboard | 1 |
| Jumper Cable | 5 |

Code with English comments: [`en/main.py`](en/main.py)

Step-by-step guide and troubleshooting: [bluegrays.com](https://bluegrays.com/en/projects/raspberry-pi-pico-alternating-two-leds-gp14-gp13-d8164)
