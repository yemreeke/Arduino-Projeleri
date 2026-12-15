# Deneyap Kart ile Tek Tuşla Lamba: Butonla LED Aç Kapa ve Kenar Algılama

**[English](#english)** · [Deneyap Kart projeleri](../README.md) · Seviye: Başlangıç

<img src="kapak.webp" alt="Deneyap Kart ile Tek Tuşla Lamba: Butonla LED Aç Kapa ve Kenar Algılama" width="560">

Deneyap Kart'ın üstündeki BUT düğmesine bir bas, LED yansın; bir daha bas, sönsün. Abajur düğmesi gibi çalışır. Butonu basılı tutmak bir şey değiştirmez, yalnız basma anı sayılır. Butonun sıçraması 50 ms beklenerek ayıklanır, böylece bir basış hep bir kez sayılır. Ek parça gerekmez, kart ve USB kablosu yeter. Seri Port Ekranı'nda lambanın her açılışını ve kapanışını da görürsün.

## Malzemeler

| Parça | Adet |
|---|---|
| Deneyap Kart 1A v2 | 1 |

## Devre şeması

<img src="devre.webp" alt="Devre şeması" width="800">

## Kod

[`04-tek-tusla-lamba.ino`](04-tek-tusla-lamba.ino)

Adım adım anlatım ve sorun giderme: [bluegrays.com](https://bluegrays.com/tr/projeler/deneyap-kart-ile-tek-tusla-lamba-d8852)

---

## English

### One-Button Lamp with the Deneyap Kart: Toggle the LED with a Button and Edge Detection

Level: Beginner

Press the BUT button on the Deneyap Kart once and the LED turns on; press it again and it turns off. It works like the switch on a desk lamp. Holding the button changes nothing, only the moment of pressing counts. Button bounce is filtered out by waiting 50 ms, so one press always counts once. No extra parts are needed, the board and a USB cable are enough. The Serial Monitor also shows every time the lamp turns on and off.

| Part | Qty |
|---|---|
| Deneyap Kart 1A v2 | 1 |

Code with English comments: [`en/en.ino`](en/en.ino)

Step-by-step guide and troubleshooting: [bluegrays.com](https://bluegrays.com/en/projects/deneyap-kart-one-button-lamp-d8852)
