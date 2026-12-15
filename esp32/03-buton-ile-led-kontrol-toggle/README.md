# ESP32 Buton ile LED Kontrol (Toggle)

**[English](#english)** · [ESP32 projeleri](../README.md) · Seviye: Başlangıç

<img src="kapak.webp" alt="ESP32 Buton ile LED Kontrol (Toggle)" width="560">

Butona her basıldığında LED'in durumu değişir: açıksa kapanır, kapalıysa açılır. Klasik toggle (geçiş) pattern'i. Debounce (sıçrama önleme) ile butonun mekanik gürültüsünü temizleyerek tek basışta tek değişim sağlarız.

## Malzemeler

| Parça | Adet |
|---|---|
| ESP32 | 1 |
| Push buton | 1 |
| Led | 1 |
| Direnç (220R) | 1 |
| Breadboard | 1 |
| Jumper Kablo | 5 |

## Devre şeması

<img src="devre.webp" alt="Devre şeması" width="800">

## Kod

[`03-buton-ile-led-kontrol-toggle.ino`](03-buton-ile-led-kontrol-toggle.ino)

Adım adım anlatım ve sorun giderme: [bluegrays.com](https://bluegrays.com/tr/projeler/esp32-buton-ile-led-kontrol-toggle) · [Video](https://www.youtube.com/watch?v=yPpD3w53pKo)

---

## English

### ESP32 LED Control with Pushbutton (Toggle)

Level: Beginner

Each time the button is pressed the state of the LED changes: if it is on it turns off, if it is off it turns on. Classic toggle pattern. With debounce we clean up the mechanical noise of the pushbutton to ensure a single toggle with a single press.

| Part | Qty |
|---|---|
| ESP32 | 1 |
| Push button | 1 |
| LED | 1 |
| Resistor (220R) | 1 |
| Breadboard | 1 |
| Jumper Cable | 5 |

Code with English comments: [`en/en.ino`](en/en.ino)

Step-by-step guide and troubleshooting: [bluegrays.com](https://bluegrays.com/en/projects/esp32-led-control-with-pushbutton-toggle)
