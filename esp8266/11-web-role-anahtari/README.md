# ESP8266 Web Röle Anahtarı: Telefondan Dokun, NodeMCU Röleyi Açıp Kapatsın

**[English](#english)** · [ESP8266 (NodeMCU) projeleri](../README.md) · Seviye: Başlangıç

<img src="kapak.webp" alt="ESP8266 Web Röle Anahtarı: Telefondan Dokun, NodeMCU Röleyi Açıp Kapatsın" width="560">

Web sayfasındaki tek düğmeye dokun, röle **tık** diye çeksin; bir daha dokun, bıraksın. NodeMCU V3 evdeki Wi-Fi'ye bağlanır ve röleyi telefonundan yönetmeni sağlar. Röle bir anahtardır: **COM** ve **NO** uçlarına bağladığın 5 V'luk fanı ya da lambayı açıp kapatır. Modül gücünü **VIN**'den (5 V) alır; çoğu modül ters çalıştığı için kodda tek bir ayar vardır. ESP8266 yalnız 2,4 GHz ağlara bağlanır.

## Malzemeler

| Parça | Adet |
|---|---|
| NodeMCU V3 (ESP8266) | 1 |
| Röle | 1 |
| Breadboard | 1 |
| Jumper Kablo | 3 |

## Devre şeması

<img src="devre.webp" alt="Devre şeması" width="800">

## Kod

[`11-web-role-anahtari.ino`](11-web-role-anahtari.ino)

Adım adım anlatım ve sorun giderme: [bluegrays.com](https://bluegrays.com/tr/projeler/esp8266-web-role-anahtari-d8589) · [Video](https://www.youtube.com/watch?v=sGnUyJ4_sPY)

---

## English

### ESP8266 Web Relay Switch: Tap on Your Phone and the NodeMCU Switches the Relay

Level: Beginner

Tap the single button on a web page and the relay pulls in with a **click**; tap again and it releases. The NodeMCU V3 joins your home Wi-Fi and lets you run the relay from your phone. A relay is a switch: it turns the 5 V fan or lamp wired to its **COM** and **NO** terminals on and off. The module takes its power from **VIN** (5 V), and because most modules work inverted the code has one setting for that. The ESP8266 only joins 2.4 GHz networks.

| Part | Qty |
|---|---|
| NodeMCU V3 (ESP8266) | 1 |
| Relay | 1 |
| Breadboard | 1 |
| Jumper Cable | 3 |

Code with English comments: [`en/en.ino`](en/en.ino)

Step-by-step guide and troubleshooting: [bluegrays.com](https://bluegrays.com/en/projects/esp8266-web-relay-switch-d8589)
