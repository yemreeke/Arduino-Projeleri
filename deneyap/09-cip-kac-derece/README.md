# Deneyap Kart ile Çip Kaç Derece? İşlemci Sıcaklığı RGB LED Renginde

**[English](#english)** · [Deneyap Kart projeleri](../README.md) · Seviye: Başlangıç

<img src="kapak.webp" alt="Deneyap Kart ile Çip Kaç Derece? İşlemci Sıcaklığı RGB LED Renginde" width="560">

Deneyap Kart'ın işlemci çipinin içinde küçük bir sıcaklık sensörü var. Bu proje onu okur ve kartın RGB LED'ini sıcaklığa göre boyar: çip serinse mavi, ısındıkça mor, sıcaksa kırmızı. Seri Port Ekranı'nda her saniye çipin kaç derece olduğunu görürsün. Ek parça gerekmez. Ölçülen oda değil, çipin kendi sıcaklığıdır. Deneyap Kart ve Kart 1A dışındaki 5 kartta çalışır.

## Malzemeler

| Parça | Adet |
|---|---|
| Deneyap Kart 1A v2 | 1 |

## Devre şeması

<img src="devre.webp" alt="Devre şeması" width="800">

## Kod

[`09-cip-kac-derece.ino`](09-cip-kac-derece.ino)

Adım adım anlatım ve sorun giderme: [bluegrays.com](https://bluegrays.com/tr/projects/deneyap-kart-ile-cip-kac-derece-d8857)

---

## English

### How Hot Is the Chip? Deneyap Kart Processor Temperature as RGB LED Colour

Level: Beginner

There is a tiny temperature sensor inside the processor chip of the Deneyap Kart. This project reads it and paints the board's RGB LED by the temperature: blue when the chip is cool, purple as it warms up, red when it is hot. The Serial Monitor shows the chip temperature every second. No extra parts are needed. This is the chip's own temperature, not the room's. Runs on 5 boards, all except the Deneyap Kart and Kart 1A.

| Part | Qty |
|---|---|
| Deneyap Kart 1A v2 | 1 |

Code with English comments: [`en/en.ino`](en/en.ino)

Step-by-step guide and troubleshooting: [bluegrays.com](https://bluegrays.com/en/projects/deneyap-kart-chip-temperature-d8857)
