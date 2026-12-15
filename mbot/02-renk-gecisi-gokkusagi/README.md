# mBot ile Renk Geçişi: RGB LED'lerde Gökkuşağı

**[English](#english)** · [Makeblock mBot projeleri](../README.md) · Seviye: Başlangıç

<img src="kapak.webp" alt="mBot ile Renk Geçişi: RGB LED'lerde Gökkuşağı" width="560">

mBot'un kartındaki iki RGB LED gökkuşağının renkleri arasında yumuşakça geçer: kırmızıdan yeşile, yeşilden maviye, maviden yine kırmızıya. Sol LED renk çemberinde sağdakinin biraz önünden gider, böylece ikisi hep farklı tonda yanar. Ek parça gerekmez. Tek bir sayı (0-255) çemberdeki yeri tutar; kod onu kırmızı, yeşil ve mavi değerlerine çevirir.

## Malzemeler

| Parça | Adet |
|---|---|
| mBot (mCore) | 1 |

## Devre şeması

<img src="devre.webp" alt="Devre şeması" width="800">

## Kod

[`02-renk-gecisi-gokkusagi.ino`](02-renk-gecisi-gokkusagi.ino) · Kütüphaneler: [Makeblock-Libraries](https://github.com/Makeblock-official/Makeblock-Libraries)

Adım adım anlatım ve sorun giderme: [bluegrays.com](https://bluegrays.com/tr/projeler/mbot-renk-gecisi-gokkusagi-d8545) · [Video](https://www.youtube.com/watch?v=KcZLmUBgaw8)

---

## English

### Color Fade with mBot: A Rainbow on the RGB LEDs

Level: Beginner

The two RGB LEDs on the mBot's board fade smoothly through the colors of the rainbow: from red to green, green to blue and blue back to red. The left LED runs a little ahead of the right one on the color wheel, so the two always show different shades. No extra parts. A single number (0-255) holds the place on the wheel, and the code turns it into red, green and blue values.

| Part | Qty |
|---|---|
| mBot (mCore) | 1 |

Code with English comments: [`en/en.ino`](en/en.ino) · Libraries: [Makeblock-Libraries](https://github.com/Makeblock-official/Makeblock-Libraries)

Step-by-step guide and troubleshooting: [bluegrays.com](https://bluegrays.com/en/projects/mbot-color-fade-rainbow-d8545)
