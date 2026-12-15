# ESP32 RGB LED Kontrolü

**[English](#english)** · [ESP32 projeleri](../README.md) · Seviye: Başlangıç

<img src="kapak.webp" alt="ESP32 RGB LED Kontrolü" width="560">

3 ayrı LED yerine tek RGB LED ile sınırsız renk üretme. Arduino'daki gibi analogWrite() ile R/G/B değerlerini ayarlayarak gökkuşağı geçişi yaparız. Renk teorisi (red+green=yellow gibi) pratik olarak görülür.

## Malzemeler

| Parça | Adet |
|---|---|
| ESP32 | 1 |
| RGB Led | 1 |
| Direnç (330R) | 3 |
| Breadboard | 1 |
| Jumper Kablo | 5 |

## Devre şeması

<img src="devre.webp" alt="Devre şeması" width="800">

## Kod

[`08-rgb-led-kontrolu.ino`](08-rgb-led-kontrolu.ino)

Adım adım anlatım ve sorun giderme: [bluegrays.com](https://bluegrays.com/tr/projeler/esp32-rgb-led-kontrolu) · [Video](https://www.youtube.com/watch?v=TDEZJLsgmAo)

---

## English

### ESP32 RGB LED Control

Level: Beginner

Unlimited color generation with a single RGB LED instead of 3 separate LEDs. As in Arduino, we make a rainbow transition by setting the R/G/B values with analogWrite(). Color theory (such as red+green=yellow) is seen practically.

| Part | Qty |
|---|---|
| ESP32 | 1 |
| RGB Led | 1 |
| Resistor (330R) | 3 |
| Breadboard | 1 |
| Jumper Cable | 5 |

Code with English comments: [`en/en.ino`](en/en.ino)

Step-by-step guide and troubleshooting: [bluegrays.com](https://bluegrays.com/en/projects/esp32-rgb-led-control)
