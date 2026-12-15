# Raspberry Pi Pico Buton Debounce Karşılaştırma: IRQ vs Software Polling

**[English](#english)** · [Raspberry Pi Pico projeleri](../README.md) · Seviye: Orta

<img src="kapak.webp" alt="Raspberry Pi Pico Buton Debounce Karşılaştırma: IRQ vs Software Polling" width="560">

Butona bir kez bastığında kod 3-4 kez saydıysa nedeni contact bounce: buton metal kontakları temas anında mikrosaniyeler içinde defalarca açılıp kapanır! Bu projede aynı butonu 2 farklı yöntemle sayıp Serial'da yan yana karşılaştırıyoruz: RAW polling (bounce'u yakalar, hatalı sayar) ve IRQ + yazılımsal debounce (doğru sayar).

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

Adım adım anlatım ve sorun giderme: [bluegrays.com](https://bluegrays.com/tr/projects/raspberry-pi-pico-buton-debounce-karsilastirma-irq-vs-software-polling-gp5-gp4-d8174) · [Video](https://www.youtube.com/watch?v=s_nujjx99Ts)

---

## English

### Raspberry Pi Pico Button Debounce: IRQ vs Software Polling

Level: Intermediate

If one press of a button made your code count 3-4 times, the culprit is contact bounce: the button's metal contacts open and close many times within microseconds as they touch! In this project we count the same button in 2 different ways and compare them side by side in Serial: RAW polling (catches the bounce and miscounts) and IRQ + software debounce (counts correctly).

| Part | Qty |
|---|---|
| Raspberry Pi Pico W | 1 |
| LED | 1 |
| Resistor (220Ω) | 1 |
| Push button | 1 |
| Breadboard | 1 |
| Jumper Cable | 5 |

Code with English comments: [`en/main.py`](en/main.py)

Step-by-step guide and troubleshooting: [bluegrays.com](https://bluegrays.com/en/projects/raspberry-pi-pico-button-debounce-irq-vs-software-polling-gp5-gp4-d8174)
