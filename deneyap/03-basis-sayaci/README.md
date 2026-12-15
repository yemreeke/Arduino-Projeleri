# Deneyap Kart ile Basış Sayacı: Kart Üstü Buton ve Renk Değiştiren RGB LED

**[English](#english)** · [Deneyap Kart projeleri](../README.md) · Seviye: Başlangıç

<img src="kapak.webp" alt="Deneyap Kart ile Basış Sayacı: Kart Üstü Buton ve Renk Değiştiren RGB LED" width="560">

Deneyap Kart'ın üstündeki BUT butonuna her bastığında sayı bir artar ve RGB LED sıradaki renge geçer: kırmızı, yeşil, mavi, sarı, camgöbeği, mor, sonra yeniden kırmızı. Seri Port Ekranı'nda basış sayısını görürsün. Butonun sıçraması 50 ms beklenerek ayıklanır, bu yüzden bir basış hep bir kez sayılır. Ek parça gerekmez, kart ve USB kablosu yeter. Aynı kod 7 Deneyap kartının hepsinde çalışır.

## Malzemeler

| Parça | Adet |
|---|---|
| Deneyap Kart 1A v2 | 1 |

## Devre şeması

<img src="devre.webp" alt="Devre şeması" width="800">

## Kod

[`03-basis-sayaci.ino`](03-basis-sayaci.ino)

Adım adım anlatım ve sorun giderme: [bluegrays.com](https://bluegrays.com/tr/projeler/deneyap-kart-ile-basis-sayaci-d8851)

---

## English

### Press Counter with the Deneyap Kart: Onboard Button and a Colour-Changing RGB LED

Level: Beginner

Every time you press the BUT button on the Deneyap Kart, the count goes up by one and the RGB LED moves to the next colour: red, green, blue, yellow, cyan, magenta, then red again. The Serial Monitor shows the press count. Button bounce is filtered out by waiting 50 ms, so one press always counts once. No extra parts are needed, just the board and a USB cable. The same code runs on all 7 Deneyap boards.

| Part | Qty |
|---|---|
| Deneyap Kart 1A v2 | 1 |

Code with English comments: [`en/en.ino`](en/en.ino)

Step-by-step guide and troubleshooting: [bluegrays.com](https://bluegrays.com/en/projects/deneyap-kart-press-counter-d8851)
