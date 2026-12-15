# mBot ile Mesafeye Göre Renk Değiştiren LED

**[English](#english)** · [Makeblock mBot projeleri](../README.md) · Seviye: Başlangıç

<img src="kapak.webp" alt="mBot ile Mesafeye Göre Renk Değiştiren LED" width="560">

mBot'un önüne bir cisim yaklaştıkça karttaki iki LED renk değiştirir: uzakta yeşil, ortada sarı, yakında kırmızı. Ek parça gerekmez. Sınırlar **20** ve **50** santimetredir; mesafe saniyede on kez ölçülür.

## Malzemeler

| Parça | Adet |
|---|---|
| mBot (mCore) | 1 |

## Devre şeması

<img src="devre.webp" alt="Devre şeması" width="800">

## Kod

[`13-mesafe-renkli-led.ino`](13-mesafe-renkli-led.ino) · Kütüphaneler: [MakeBlock Drive Updated](https://github.com/nbourre/Makeblock-Libraries) 3.31.0

Adım adım anlatım ve sorun giderme: [bluegrays.com](https://bluegrays.com/tr/projeler/mbot-mesafe-renkli-led-d8575) · [Video](https://www.youtube.com/watch?v=Ha3cepzl4Yo)

---

## English

### mBot Distance Color LED: Green, Yellow, Red by Distance

Level: Beginner

As an object gets closer to the front of the mBot, the two LEDs on the board change color: green when far, yellow in the middle, red when near. No extra parts are needed. The limits are **20** and **50** centimeters; the distance is measured ten times a second.

| Part | Qty |
|---|---|
| mBot (mCore) | 1 |

Code with English comments: [`en/en.ino`](en/en.ino) · Libraries: [MakeBlock Drive Updated](https://github.com/nbourre/Makeblock-Libraries) 3.31.0

Step-by-step guide and troubleshooting: [bluegrays.com](https://bluegrays.com/en/projects/mbot-distance-color-led-d8575)
