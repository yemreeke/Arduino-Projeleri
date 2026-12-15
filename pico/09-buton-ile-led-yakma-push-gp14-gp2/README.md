# Raspberry Pi Pico Buton ile LED Yakma (Push)

**[English](#english)** · [Raspberry Pi Pico projeleri](../README.md) · Seviye: Başlangıç

<img src="kapak.webp" alt="Raspberry Pi Pico Buton ile LED Yakma (Push)" width="560">

Pico ile ilk input projesi: buton okuma! Butona basıldıkça LED yanar, bırakıldıkça söner. Bu proje LED animasyonlarından sonraki büyük adım: Pico'ya dünyadan sinyal girişi. Yeni öğrenme: Pin.IN (input mode), Pin.PULL_UP (dahili pull-up direnci: buton için standart), button.value() okuma. GP14 LED, GP2 buton (dahili PULL_UP). Buton basılınca sinyal LOW (0), bırakılınca HIGH (1): bu ters mantık ilk başta kafa karıştırıcı ama endüstri standardı.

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

Adım adım anlatım ve sorun giderme: [bluegrays.com](https://bluegrays.com/tr/projects/raspberry-pi-pico-buton-ile-led-yakma-push-gp14-gp2-d8170) · [Video](https://www.youtube.com/watch?v=q4e-FOqi_O8)

---

## English

### Raspberry Pi Pico Button Controlled LED (Push)

Level: Beginner

First input project with Pico: button read! LED lights while button is pressed, off when released. This is the big step after LED animations: signal input from the world to Pico. Learn Pin.IN (input mode), Pin.PULL_UP (internal pull-up resistor: standard for buttons), button.value() reading. GP14 LED, GP2 button (internal PULL_UP). Pressed = LOW (0), released = HIGH (1): reverse logic seems confusing at first but is industry standard.

| Part | Qty |
|---|---|
| Raspberry Pi Pico W | 1 |
| LED | 1 |
| Resistor (220Ω) | 1 |
| Push button | 1 |
| Breadboard | 1 |
| Jumper Cable | 5 |

Code with English comments: [`en/main.py`](en/main.py)

Step-by-step guide and troubleshooting: [bluegrays.com](https://bluegrays.com/en/projects/raspberry-pi-pico-button-controlled-led-push-gp14-gp2-d8170)
