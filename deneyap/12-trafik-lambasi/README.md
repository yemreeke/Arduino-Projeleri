# Deneyap Kart ile Tek LED'le Trafik Lambası: Yaya Butonu ve Durum Makinesi

**[English](#english)** · [Deneyap Kart projeleri](../README.md) · Seviye: Başlangıç

<img src="kapak.webp" alt="Deneyap Kart ile Tek LED'le Trafik Lambası: Yaya Butonu ve Durum Makinesi" width="560">

Deneyap Kart'ın üstündeki tek RGB LED'i trafik lambasına çevir. LED 6 saniye yeşil, 2 saniye sarı, 5 saniye kırmızı yanar ve baştan başlar. BUT butonu yaya isteğidir: yeşil en az 2 saniye yandıktan sonra sarıya geçer, ardından kırmızı 8 saniye yanar ve yayalar geçer. Her renk ve her istek Seri Port Ekranı'na yazılır. Ek parça gerekmez, kart ve USB kablosu yeter.

## Malzemeler

| Parça | Adet |
|---|---|
| Deneyap Kart 1A v2 | 1 |

## Devre şeması

<img src="devre.webp" alt="Devre şeması" width="800">

## Kod

[`12-trafik-lambasi.ino`](12-trafik-lambasi.ino)

Adım adım anlatım ve sorun giderme: [bluegrays.com](https://bluegrays.com/tr/projeler/deneyap-kart-ile-trafik-lambasi-d8860)

---

## English

### Single-LED Traffic Light with the Deneyap Kart: a Pedestrian Button and a State Machine

Level: Beginner

Turn the single RGB LED on the Deneyap Kart into a traffic light. It lights green for 6 seconds, yellow for 2 and red for 5, then starts again. The BUT button is a pedestrian request: once green has been on for at least 2 seconds it turns yellow, then red stays on for 8 seconds and the pedestrians cross. Every colour and every request is written to the Serial Monitor. No extra parts, just the board and a USB cable.

| Part | Qty |
|---|---|
| Deneyap Kart 1A v2 | 1 |

Code with English comments: [`en/en.ino`](en/en.ino)

Step-by-step guide and troubleshooting: [bluegrays.com](https://bluegrays.com/en/projects/deneyap-kart-traffic-light-d8860)
