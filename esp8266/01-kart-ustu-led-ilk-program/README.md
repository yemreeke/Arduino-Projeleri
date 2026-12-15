# ESP8266 Kart Üstü LED ile İlk Program: NodeMCU'da Yavaş Yanıp Sönme ve Kalp Atışı

**[English](#english)** · [ESP8266 (NodeMCU) projeleri](../README.md) · Seviye: Başlangıç

<img src="kapak.webp" alt="ESP8266 Kart Üstü LED ile İlk Program: NodeMCU'da Yavaş Yanıp Sönme ve Kalp Atışı" width="560">

ESP8266'ya ilk kodunu yükle. NodeMCU V3'ü USB kablosuyla bilgisayara bağlaman yeter, başka parça gerekmez. Kart üstündeki mavi LED önce üç kez yavaşça yanıp söner, sonra dört kez kalp atışı gibi çift vuruş yapar ve baştan başlar. Bu LED ters çalışır: pine **LOW** yazınca yanar, **HIGH** yazınca söner. Seri Port Ekranı'nda hangi bölümün çalıştığını da görürsün.

## Malzemeler

| Parça | Adet |
|---|---|
| NodeMCU V3 (ESP8266) | 1 |

## Devre şeması

<img src="devre.webp" alt="Devre şeması" width="800">

## Kod

[`01-kart-ustu-led-ilk-program.ino`](01-kart-ustu-led-ilk-program.ino)

Adım adım anlatım ve sorun giderme: [bluegrays.com](https://bluegrays.com/tr/projeler/esp8266-kart-ustu-led-ilk-program-d8538) · [Video](https://www.youtube.com/watch?v=q0FK8Sq2ULk)

---

## English

### ESP8266 First Program with the Onboard LED: Slow Blink and Heartbeat on a NodeMCU

Level: Beginner

Upload your first code to an ESP8266. All you need is a NodeMCU V3 and a USB cable, no other parts. The blue LED on the board first blinks slowly three times, then beats four times like a heart with a double flash, and starts over. This LED is inverted: writing **LOW** to the pin turns it on, **HIGH** turns it off. The Serial Monitor also shows which part is running.

| Part | Qty |
|---|---|
| NodeMCU V3 (ESP8266) | 1 |

Code with English comments: [`en/en.ino`](en/en.ino)

Step-by-step guide and troubleshooting: [bluegrays.com](https://bluegrays.com/en/projects/esp8266-first-program-onboard-led-d8538)
