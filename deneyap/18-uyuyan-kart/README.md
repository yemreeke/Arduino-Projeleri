# Deneyap Kart ile Uyuyan Kart: Derin Uyku, Butonla Uyanma ve RTC Belleği

**[English](#english)** · [Deneyap Kart projeleri](../README.md) · Seviye: Orta

<img src="kapak.webp" alt="Deneyap Kart ile Uyuyan Kart: Derin Uyku, Butonla Uyanma ve RTC Belleği" width="560">

Deneyap Kart'ı uyut, butona basınca uyansın. Kart uyanınca kaç kez uyandığını LED ile gösterir: onlar uzun, birler kısa yanışla. Sonra derin uykuya geçer ve neredeyse hiç pil harcamaz. Uyanma sayısı, uykuda silinmeyen RTC belleğinde durur. Seri Port Ekranı'nda uyanma sebebini görürsün. Kart G'de buton derin uykudan uyandıramadığı için hafif uyku kullanılır. Ek parça gerekmez.

## Malzemeler

| Parça | Adet |
|---|---|
| Deneyap Kart 1A v2 | 1 |

## Devre şeması

<img src="devre.webp" alt="Devre şeması" width="800">

## Kod

[`18-uyuyan-kart.ino`](18-uyuyan-kart.ino)

Adım adım anlatım ve sorun giderme: [bluegrays.com](https://bluegrays.com/tr/projeler/deneyap-kart-ile-uyuyan-kart-d8866)

---

## English

### Sleeping Board with the Deneyap Kart: Deep Sleep, Button Wake Up and RTC Memory

Level: Intermediate

Put the Deneyap Kart to sleep and wake it with the button. When it wakes, the board shows with the LED how many times it has woken: tens as long blinks, ones as short blinks. Then it goes into deep sleep and uses almost no battery. The wake count stays in RTC memory, which sleep does not erase. The Serial Monitor shows the wake reason. On the Kart G the button cannot wake deep sleep, so light sleep is used. No extra parts are needed.

| Part | Qty |
|---|---|
| Deneyap Kart 1A v2 | 1 |

Code with English comments: [`en/en.ino`](en/en.ino)

Step-by-step guide and troubleshooting: [bluegrays.com](https://bluegrays.com/en/projects/deneyap-kart-sleeping-board-d8866)
