# Raspberry Pi Pico Harici LED Yakma (Breadboard)

**[English](#english)** · [Raspberry Pi Pico projeleri](../README.md) · Seviye: Başlangıç

<img src="kapak.webp" alt="Raspberry Pi Pico Harici LED Yakma (Breadboard)" width="560">

Pico'nun dahili LED'inden sonraki adım: breadboard'a harici bir LED bağlayıp GP14 pini üzerinden kontrol etmek. Bu projede Pico'nun herhangi bir GPIO pinini çıkış olarak kullanmayı, LED'in kutuplarını (uzun bacak = anot/+, kısa bacak = katot/–) ve akım sınırlama direncinin (220Ω) neden şart olduğunu öğreniyorsun. Direnci koymazsan LED'e aşırı akım gider ve yanabilir.

## Malzemeler

| Parça | Adet |
|---|---|
| Raspberry Pi Pico W | 1 |
| Led | 1 |
| Direnç (220Ω) | 1 |
| Breadboard | 1 |
| Jumper Kablo | 3 |

## Devre şeması

<img src="devre.webp" alt="Devre şeması" width="800">

## Kod

[`main.py`](main.py)

Adım adım anlatım ve sorun giderme: [bluegrays.com](https://bluegrays.com/tr/projects/raspberry-pi-pico-harici-led-yakma-gp14-breadboard) · [Video](https://www.youtube.com/watch?v=dr_zdtg20dw)

---

## English

### Raspberry Pi Pico: Controlling an External LED (Breadboard)

Level: Beginner

The next step after the Pico's built-in LED: connect an external LED on a breadboard and control it through pin GP14. You'll learn how to use any of the Pico's GPIO pins as an output, the LED's polarity (long leg = anode/+, short leg = cathode/–) and why a current-limiting resistor (220Ω) is a must. Without the resistor, too much current flows through the LED and it can burn out.

| Part | Qty |
|---|---|
| Raspberry Pi Pico W | 1 |
| LED | 1 |
| Resistor (220Ω) | 1 |
| Breadboard | 1 |
| Jumper Cable | 3 |

Code with English comments: [`en/main.py`](en/main.py)

Step-by-step guide and troubleshooting: [bluegrays.com](https://bluegrays.com/en/projects/raspberry-pi-pico-external-led-blink-gp14-breadboard)
