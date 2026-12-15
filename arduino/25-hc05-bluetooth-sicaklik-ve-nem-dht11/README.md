# Arduino Uno + HC-05 Bluetooth Sıcaklık ve Nem (DHT11)

**[English](#english)** · [Arduino Uno projeleri](../README.md) · Seviye: Başlangıç

<img src="kapak.webp" alt="Arduino Uno + HC-05 Bluetooth Sıcaklık ve Nem (DHT11)" width="560">

Odanın sıcaklığını ve nemini telefonda canlı izle: **Arduino Uno** **DHT11**'i 2 saniyede bir okur, **HC-05** değerleri Bluetooth ile yollar; internet gerekmez. **Yalnız Android:** iPhone HC-05'e bağlanamaz, iPhone için HM-10 kullan. HC-05'i telefonun Bluetooth ayarlarından eşleştir, sonra **Atölyem › Cihazlarım › Yeni cihaz ekle › Bluetooth** yolunda **Arduino Uno + HC-05/06** kartını ve Sıcaklık ve nem şablonunu seç, **Kodu al** ile kodu yükle.

## Malzemeler

| Parça | Adet |
|---|---|
| Arduino Uno | 1 |
| HC-05 Bluetooth Modülü | 1 |
| DHT11 | 1 |
| Direnç (1kΩ) | 1 |
| Direnç (2kΩ) | 1 |
| Breadboard | 1 |
| Jumper Kablo | 10 |

## Devre şeması

<img src="devre.webp" alt="Devre şeması" width="800">

## Kod

[`25-hc05-bluetooth-sicaklik-ve-nem-dht11.ino`](25-hc05-bluetooth-sicaklik-ve-nem-dht11.ino) · Kütüphaneler: DHT sensor library

Adım adım anlatım ve sorun giderme: [bluegrays.com](https://bluegrays.com/tr/projeler/arduino-uno-hc05-bluetooth-sicaklik-ve-nem-dht11-d8669) · [Video](https://www.youtube.com/watch?v=pjof9I5f2ck)

---

## English

### Arduino Uno + HC-05 Bluetooth Temperature and Humidity (DHT11)

Level: Beginner

Watch your room's temperature and humidity live on your phone: the **Arduino Uno** reads a **DHT11** every 2 seconds and the **HC-05** sends the values over Bluetooth, no internet needed. **Android only:** iPhones can't connect to the HC-05, use an HM-10 for iPhone. Pair the HC-05 in your phone's Bluetooth settings, then go to **Workshop › Devices › Add a device › Bluetooth**, pick **Arduino Uno + HC-05/06** and Temperature and humidity, and upload the code from **Get the code**.

| Part | Qty |
|---|---|
| Arduino Uno | 1 |
| HC-05 Bluetooth Module | 1 |
| DHT11 | 1 |
| Resistor (1kΩ) | 1 |
| Resistor (2kΩ) | 1 |
| Breadboard | 1 |
| Jumper Cable | 10 |

Code with English comments: [`en/en.ino`](en/en.ino) · Libraries: DHT sensor library

Step-by-step guide and troubleshooting: [bluegrays.com](https://bluegrays.com/en/projects/arduino-uno-hc05-bluetooth-temperature-and-humidity-dht11-d8669)
