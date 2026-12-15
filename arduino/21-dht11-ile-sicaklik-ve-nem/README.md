# DHT11 İle Sıcaklık Ve Nem

**[English](#english)** · [Arduino Uno projeleri](../README.md) · Seviye: Orta

<img src="kapak.webp" alt="DHT11 İle Sıcaklık Ve Nem" width="560">

Odan kaç derece, hava nemli mi, kuru mu? DHT11 sensörü sıcaklığı ve nemi ölçer, Arduino da bu değerleri iki satırlık LCD ekrana yazar ve birkaç saniyede bir yeniler. Sensöre bir şey olursa ekranda hata mesajı belirir; kendi küçük hava istasyonunun ilk adımını atmış olursun.

## Malzemeler

| Parça | Adet |
|---|---|
| Arduino Uno | 1 |
| Breadboard | 1 |
| I2C 2x16 LCD Ekran | 1 |
| Direnç (10k) | 1 |
| DHT11 | 1 |
| Jumper Kablo | 8 |

## Devre şeması

<img src="devre.webp" alt="Devre şeması" width="800">

## Kod

[`21-dht11-ile-sicaklik-ve-nem.ino`](21-dht11-ile-sicaklik-ve-nem.ino) · Kütüphaneler: LiquidCrystal I2C, DHT sensor library

Adım adım anlatım ve sorun giderme: [bluegrays.com](https://bluegrays.com/tr/projeler/dht11-ile-sicaklik-ve-nem) · [Video](https://www.youtube.com/watch?v=carXH9Nk8Ns)

---

## English

### Temperature and Humidity with DHT11

Level: Intermediate

How warm is your room, and is the air humid or dry? The DHT11 sensor measures temperature and humidity, and the Arduino writes the values on a two-line LCD screen, refreshing every couple of seconds. If something goes wrong with the sensor, an error message appears; it's the first step toward your own little weather station.

| Part | Qty |
|---|---|
| Arduino Uno | 1 |
| Breadboard | 1 |
| I2C 2x16 LCD Display | 1 |
| Resistor (10k) | 1 |
| DHT11 | 1 |
| Jumper Cable | 8 |

Code with English comments: [`en/en.ino`](en/en.ino) · Libraries: LiquidCrystal I2C, DHT sensor library

Step-by-step guide and troubleshooting: [bluegrays.com](https://bluegrays.com/en/projects/temperature-and-humidity-with-dht11)
