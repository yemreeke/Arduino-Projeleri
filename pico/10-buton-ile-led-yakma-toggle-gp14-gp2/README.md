# Raspberry Pi Pico Buton ile LED Yakma (Toggle)

**[English](#english)** · [Raspberry Pi Pico projeleri](../README.md) · Seviye: Başlangıç

<img src="kapak.webp" alt="Raspberry Pi Pico Buton ile LED Yakma (Toggle)" width="560">

Buton ile LED: bir üst seviye! Basit buton projesinin aksine burada butonu basılı tutmana gerek yok. Bir kez bas ve bırak → LED açılır. Tekrar bas ve bırak → LED söner (toggle). Devre aynı (LED GP14, Buton GP2), ama kod büyük fark içeriyor. Yeni öğrenme: edge detection (kenar algılama: pinin 1'den 0'a düştüğü an), state tracking (önceki durumu hafızada tut), debounce (buton mekanik "bounce" sonrası yanlış tetikleme önleme). MicroPython'ın led.toggle() metodu ile tek satırda değişim.

## Malzemeler

| Parça | Adet |
|---|---|
| Raspberry Pi Pico W | 1 |
| Led | 1 |
| Direnç (220Ω) | 1 |
| Push buton | 1 |
| Breadboard | 1 |
| Jumper Kablo | 5 |

## Devre şeması

<img src="devre.webp" alt="Devre şeması" width="800">

## Kod

[`main.py`](main.py)

Adım adım anlatım ve sorun giderme: [bluegrays.com](https://bluegrays.com/tr/projeler/raspberry-pi-pico-buton-ile-led-yakma-toggle-gp14-gp2-d8171) · [Video](https://www.youtube.com/watch?v=610BRV9wYa8)

---

## English

### Raspberry Pi Pico Button Toggle LED

Level: Beginner

Button + LED: next level! Unlike the basic button project, there is no need to hold the button. Press and release → LED on. Press and release again → LED off (toggle). Same circuit (LED GP14, Button GP2), but big code difference. Learn edge detection (capturing the 1→0 falling moment), state tracking, debounce (mechanical bounce filter). MicroPython's led.toggle() swaps state in one line. Foundation of all interactive button projects (mode switcher, IRQ, double-click).

| Part | Qty |
|---|---|
| Raspberry Pi Pico W | 1 |
| LED | 1 |
| Resistor (220Ω) | 1 |
| Push button | 1 |
| Breadboard | 1 |
| Jumper Cable | 5 |

Code with English comments: [`en/main.py`](en/main.py)

Step-by-step guide and troubleshooting: [bluegrays.com](https://bluegrays.com/en/projects/raspberry-pi-pico-button-toggle-led-gp14-gp2-d8171)
