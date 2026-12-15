# ESP8266 Web Kapı Zili: Telefondaki Zile Dokun, NodeMCU Ding Dong Çalsın

**[English](#english)** · [ESP8266 (NodeMCU) projeleri](../README.md) · Seviye: Başlangıç

<img src="kapak.webp" alt="ESP8266 Web Kapı Zili: Telefondaki Zile Dokun, NodeMCU Ding Dong Çalsın" width="560">

Web sayfasındaki yuvarlak zil düğmesine dokun, breadboard'daki buzzer iki kez **ding dong** çalsın. NodeMCU V3 evdeki Wi-Fi'ye bağlanır ve bir kapı zili sayfası sunar; aynı ağdaki her telefon zili çalabilir. Melodinin süresi delay ile değil **millis** ile ölçülür; kart çalarken de sayfaya cevap verir ve sayfa zilin kaç kez çaldığını sayar. Buzzer **pasif** olmalı: aktif buzzer yalnız tek bir ses verir. ESP8266 yalnız 2,4 GHz ağlara bağlanır.

## Malzemeler

| Parça | Adet |
|---|---|
| NodeMCU V3 (ESP8266) | 1 |
| Buzzer | 1 |
| Breadboard | 1 |
| Jumper Kablo | 2 |

## Devre şeması

<img src="devre.webp" alt="Devre şeması" width="800">

## Kod

[`10-web-kapi-zili.ino`](10-web-kapi-zili.ino)

Adım adım anlatım ve sorun giderme: [bluegrays.com](https://bluegrays.com/tr/projects/esp8266-web-kapi-zili-d8565) · [Video](https://www.youtube.com/watch?v=kS8D7I2t95c)

---

## English

### ESP8266 Web Doorbell: Tap the Bell on Your Phone and the NodeMCU Plays Ding Dong

Level: Beginner

Tap the round bell button on a web page and the buzzer on your breadboard plays **ding dong** twice. The NodeMCU V3 joins your home Wi-Fi and serves a doorbell page; any phone on the same network can ring it. The melody is timed with **millis**, not delay, so the board keeps answering the page while it plays, and the page counts how many times the bell has rung. The buzzer must be a **passive** one: an active buzzer makes a single sound. The ESP8266 only joins 2.4 GHz networks.

| Part | Qty |
|---|---|
| NodeMCU V3 (ESP8266) | 1 |
| Buzzer | 1 |
| Breadboard | 1 |
| Jumper Cable | 2 |

Code with English comments: [`en/en.ino`](en/en.ino)

Step-by-step guide and troubleshooting: [bluegrays.com](https://bluegrays.com/en/projects/esp8266-web-doorbell-d8565)
