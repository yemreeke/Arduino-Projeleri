# Raspberry Pi Pico Yürüyen LED / Chasing LED (6 LED)

**[English](#english)** · [Raspberry Pi Pico projeleri](../README.md) · Seviye: Başlangıç

<img src="kapak.webp" alt="Raspberry Pi Pico Yürüyen LED / Chasing LED (6 LED)" width="560">

Pico ile klasik "yürüyen LED" animasyonu, 6 LED versiyonu! 6 LED soldan sağa sırayla yanıp sönüyor, sanki ışık dizi boyunca yürüyor. Bu projede Python listesini (LED_PINS = [14, 13, 12, 11, 10, 9]), list comprehension'ı, for döngüsüyle pin kontrolünü ve enumerate() fonksiyonunu öğreneceksin. GP9-GP14 pinlerine 6 LED bağlanır, her birinde 220Ω akım sınırlama direnci var.

## Malzemeler

| Parça | Adet |
|---|---|
| Raspberry Pi Pico W | 1 |
| Led | 6 |
| Direnç (220Ω) | 6 |
| Breadboard | 1 |
| Jumper Kablo | 12 |

## Devre şeması

<img src="devre.webp" alt="Devre şeması" width="800">

## Kod

[`main.py`](main.py)

Adım adım anlatım ve sorun giderme: [bluegrays.com](https://bluegrays.com/tr/projeler/raspberry-pi-pico-yuruyen-led-chasing-led-6-led-gp9-gp14-d8167) · [Video](https://www.youtube.com/watch?v=YG6_lFF2hUw)

---

## English

### Raspberry Pi Pico Chasing LED (6 LEDs)

Level: Beginner

The classic "running LED" animation with the Pico, 6-LED version! Six LEDs light up one after another from left to right, as if the light were walking along the row. You'll learn Python lists (LED_PINS = [14, 13, 12, 11, 10, 9]), list comprehensions, controlling pins with a for loop and enumerate(). Six LEDs go on pins GP9-GP14, each with a 220Ω current-limiting resistor.

| Part | Qty |
|---|---|
| Raspberry Pi Pico W | 1 |
| LED | 6 |
| Resistor (220Ω) | 6 |
| Breadboard | 1 |
| Jumper Cable | 12 |

Code with English comments: [`en/main.py`](en/main.py)

Step-by-step guide and troubleshooting: [bluegrays.com](https://bluegrays.com/en/projects/raspberry-pi-pico-chasing-led-6-leds-gp9-gp14-d8167)
