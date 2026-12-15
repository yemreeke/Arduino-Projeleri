# Deneyap Kart ile Oda İklim Lambası: DHT11 ile Sıcaklık ve Nem, Soğukta Mavi Sıcakta Kırmızı LED

**[English](#english)** · [Deneyap Kart projeleri](../README.md) · Seviye: Başlangıç

<img src="kapak.webp" alt="Deneyap Kart ile Oda İklim Lambası: DHT11 ile Sıcaklık ve Nem, Soğukta Mavi Sıcakta Kırmızı LED" width="560">

Odanın havasını renkle gösteren bir lamba yap. DHT11 sıcaklık ve nem sensörünü Deneyap Kart'ın 3V3, GND ve D0 pinlerine bağla. Kart iki saniyede bir sıcaklığı ve nemi ölçüp Seri Port Ekranı'na yazar. RGB LED serin odada mavi, ısındıkça mor, sıcak odada kırmızı yanar. Arduino IDE'de DHT sensor library kütüphanesini kurman gerekir.

## Malzemeler

| Parça | Adet |
|---|---|
| Deneyap Kart 1A v2 | 1 |
| DHT11 | 1 |
| Jumper Kablo | 3 |

## Devre şeması

<img src="devre.webp" alt="Devre şeması" width="800">

## Kod

[`23-oda-iklim-lambasi.ino`](23-oda-iklim-lambasi.ino) · Kütüphaneler: DHT sensor library

Adım adım anlatım ve sorun giderme: [bluegrays.com](https://bluegrays.com/tr/projeler/deneyap-kart-ile-oda-iklim-lambasi-d8871)

---

## English

### Room Climate Lamp with the Deneyap Kart: Temperature and Humidity with a DHT11, Blue When Cold and Red When Hot

Level: Beginner

Build a lamp that shows the air in your room as a colour. Connect the DHT11 temperature and humidity sensor to the 3V3, GND and D0 pins of the Deneyap Kart. Every two seconds the board measures the temperature and humidity and prints them to the Serial Monitor. The RGB LED is blue in a cool room, purple as it warms up and red in a hot room. You need to install the DHT sensor library in the Arduino IDE.

| Part | Qty |
|---|---|
| Deneyap Kart 1A v2 | 1 |
| DHT11 | 1 |
| Jumper Cable | 3 |

Code with English comments: [`en/en.ino`](en/en.ino) · Libraries: DHT sensor library

Step-by-step guide and troubleshooting: [bluegrays.com](https://bluegrays.com/en/projects/deneyap-kart-room-climate-lamp-d8871)
