# ESP32 DHT22 Sıcaklık ve Nem (LCD Ekranlı)

**[English](#english)** · [ESP32 projeleri](../README.md) · Seviye: Orta

<img src="kapak.webp" alt="ESP32 DHT22 Sıcaklık ve Nem (LCD Ekranlı)" width="560">

DHT22 sensörü ile ortam sıcaklığını ve nem oranını ölçüp 16x2 I2C LCD ekranda gerçek zamanlı olarak gösteren bir projedir. Adafruit DHT kütüphanesi kullanılarak tek kablo (one-wire) protokolü ile sensörden veri okunur. Bu proje, IoT hava istasyonu, akıllı ev otomasyonu veya seralarda ortam takip sistemlerinin temelini oluşturur. ESP32'nin GPIO 4 pini üzerinden DHT22 ile haberleşme sağlanır.

## Malzemeler

| Parça | Adet |
|---|---|
| ESP32 (ESP32 DevKit V1) | 1 |
| DHT22 | 1 |
| Direnç (10kΩ (DHT22 DATA pull-up)) | 1 |
| Breadboard | 1 |
| Jumper Kablo (Erkek-Erkek) | 3 |
| I2C 2x16 LCD Ekran | 1 |

## Devre şeması

<img src="devre.webp" alt="Devre şeması" width="800">

## Kod

[`11-dht22-sicaklik-ve-nem-lcd-ekranli.ino`](11-dht22-sicaklik-ve-nem-lcd-ekranli.ino) · Kütüphaneler: LiquidCrystal I2C, DHT sensor library

Adım adım anlatım ve sorun giderme: [bluegrays.com](https://bluegrays.com/tr/projeler/esp32-dht22-sicaklik-ve-nem-lcd-ekranli-d127) · [Video](https://www.youtube.com/watch?v=umsA6g5RP3s)

---

## English

### ESP32 DHT22 Temperature and Humidity (with LCD Display)

Level: Intermediate

This project measures ambient temperature and humidity using a DHT22 sensor and displays the data in real time on a 16x2 I2C LCD. Data is read from the sensor using the one-wire protocol via the Adafruit DHT library. This project serves as the foundation for IoT weather stations, smart home automation, or environmental monitoring systems in greenhouses. Communication with the DHT22 is established via the ESP32's GPIO 4 pin.

| Part | Qty |
|---|---|
| ESP32 (ESP32 DevKit V1) | 1 |
| DHT22 | 1 |
| Resistor (10kΩ (DHT22 DATA pull-up)) | 1 |
| Breadboard | 1 |
| Jumper Cable (Male-male) | 3 |
| I2C 2x16 LCD Display | 1 |

Code with English comments: [`en/en.ino`](en/en.ino) · Libraries: LiquidCrystal I2C, DHT sensor library

Step-by-step guide and troubleshooting: [bluegrays.com](https://bluegrays.com/en/projects/esp32-dht22-temperature-and-humidity-lcd-display-d127)
