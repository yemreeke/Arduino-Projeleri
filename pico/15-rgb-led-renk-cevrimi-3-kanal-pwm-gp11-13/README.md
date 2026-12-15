# Raspberry Pi Pico RGB LED Renk Çevrimi (3 Kanal PWM)

**[English](#english)** · [Raspberry Pi Pico projeleri](../README.md) · Seviye: Başlangıç

<img src="kapak.webp" alt="Raspberry Pi Pico RGB LED Renk Çevrimi (3 Kanal PWM)" width="560">

Tek LED, milyonlarca renk! RGB LED'in içinde aslında 3 ayrı LED var: kırmızı, yeşil ve mavi. Pico'nun 3 ayrı PWM kanalıyla her birinin parlaklığını ayrı ayrı ayarlayınca renkler karışır: kırmızı + yeşil = sarı, yeşil + mavi = camgöbeği, üçü birden = beyaz. Bu projede LED 8 renk arasında sırayla dönüyor.

## Malzemeler

| Parça | Adet |
|---|---|
| Raspberry Pi Pico W | 1 |
| RGB Led | 1 |
| Direnç (220Ω) | 3 |
| Breadboard | 1 |
| Jumper Kablo | 4 |

## Devre şeması

<img src="devre.webp" alt="Devre şeması" width="800">

## Kod

[`main.py`](main.py)

Adım adım anlatım ve sorun giderme: [bluegrays.com](https://bluegrays.com/tr/projects/raspberry-pi-pico-rgb-led-renk-cevrimi-3-kanal-pwm-gp11-13-d8176) · [Video](https://www.youtube.com/watch?v=qt3ExCOB11M)

---

## English

### Raspberry Pi Pico RGB LED Color Cycle (3-Channel PWM)

Level: Beginner

One LED, millions of colors! An RGB LED actually holds 3 separate LEDs: red, green and blue. Set the brightness of each one separately with the Pico's 3 PWM channels and the colors mix: red + green = yellow, green + blue = cyan, all three = white. In this project the LED cycles through 8 colors.

| Part | Qty |
|---|---|
| Raspberry Pi Pico W | 1 |
| RGB Led | 1 |
| Resistor (220Ω) | 3 |
| Breadboard | 1 |
| Jumper Cable | 4 |

Code with English comments: [`en/main.py`](en/main.py)

Step-by-step guide and troubleshooting: [bluegrays.com](https://bluegrays.com/en/projects/raspberry-pi-pico-rgb-led-color-cycle-3-channel-pwm-gp11-13-d8176)
