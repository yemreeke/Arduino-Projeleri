# Deneyap Kart ile Tepki Süresi Ölçer: Kart Üstü Buton ve RGB LED ile Refleks Oyunu

**[English](#english)** · [Deneyap Kart projeleri](../README.md) · Seviye: Başlangıç

<img src="kapak.webp" alt="Deneyap Kart ile Tepki Süresi Ölçer: Kart Üstü Buton ve RGB LED ile Refleks Oyunu" width="560">

Deneyap Kart ile tepki süreni ölç. Kartın üstündeki LED kırmızı yanar, 2 ile 5 saniye arasında rastgele bir anda yeşile döner. Yeşili görünce BUT butonuna bas: süren milisaniye olarak Seri Port Ekranı'na yazılır, en iyi süren saklanır ve LED 2 saniye mavi yanar. Erken basarsan LED turuncu yanar, 3 saniye içinde basmazsan tur biter. Ek parça gerekmez, kart ve USB kablosu yeter.

## Malzemeler

| Parça | Adet |
|---|---|
| Deneyap Kart 1A v2 | 1 |

## Devre şeması

<img src="devre.webp" alt="Devre şeması" width="800">

## Kod

[`06-tepki-suresi-olcer.ino`](06-tepki-suresi-olcer.ino)

Adım adım anlatım ve sorun giderme: [bluegrays.com](https://bluegrays.com/tr/projeler/deneyap-kart-ile-tepki-suresi-olcer-d8854)

---

## English

### Reaction Timer with the Deneyap Kart: a Reflex Game with the Onboard Button and RGB LED

Level: Beginner

Measure your reaction time with a Deneyap Kart. The LED on the board lights red and turns green at a random moment between 2 and 5 seconds. Press the BUT button as soon as you see green: your time goes to the Serial Monitor in milliseconds, your best time is kept and the LED lights blue for 2 seconds. Press too early and the LED turns orange; wait more than 3 seconds and the round ends. No extra parts, just the board and a USB cable.

| Part | Qty |
|---|---|
| Deneyap Kart 1A v2 | 1 |

Code with English comments: [`en/en.ino`](en/en.ino)

Step-by-step guide and troubleshooting: [bluegrays.com](https://bluegrays.com/en/projects/deneyap-kart-reaction-timer-d8854)
