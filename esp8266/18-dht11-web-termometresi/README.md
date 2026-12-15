# ESP8266 DHT11 Web Termometresi: Odanın Sıcaklığını ve Nemini Telefonda Gör

**[English](#english)** · [ESP8266 (NodeMCU) projeleri](../README.md) · Seviye: Başlangıç

<img src="kapak.webp" alt="ESP8266 DHT11 Web Termometresi: Odanın Sıcaklığını ve Nemini Telefonda Gör" width="560">

Odanın sıcaklığını ve nemini evdeki her telefondan gör. NodeMCU V3 Wi-Fi'ye bağlanır, **DHT11** sensörünü iki saniyede bir okur ve sayfada **°C** ile **%** olarak gösterir. Sayfa yenilenmeden kendini günceller. Sensör okunamazsa eski değerler ekranda kalmaz: sayı yerine çizgi görürsün ve bir şeylerin ters gittiğini hemen anlarsın. Üç kabloyla kurulur; kodu yüklemeden önce DHT kütüphanesini kurman gerekir. ESP8266 yalnız 2,4 GHz ağlara bağlanır.

## Malzemeler

| Parça | Adet |
|---|---|
| NodeMCU V3 (ESP8266) | 1 |
| DHT11 | 1 |
| Breadboard | 1 |
| Jumper Kablo | 3 |

## Devre şeması

<img src="devre.webp" alt="Devre şeması" width="800">

## Kod

[`18-dht11-web-termometresi.ino`](18-dht11-web-termometresi.ino) · Kütüphaneler: DHT sensor library

Adım adım anlatım ve sorun giderme: [bluegrays.com](https://bluegrays.com/tr/projects/esp8266-dht11-web-termometresi-d8596) · [Video](https://www.youtube.com/watch?v=ue4005FSf6w)

---

## English

### ESP8266 DHT11 Web Thermometer: See the Temperature and Humidity of Your Room on Your Phone

Level: Beginner

See the temperature and humidity of your room on every phone in the house. The NodeMCU V3 joins your Wi-Fi, reads a **DHT11** sensor every two seconds and shows the values on a page in **°C** and **%**. The page updates itself without reloading. If the sensor cannot be read, the old values do not stay on screen: you see dashes instead of numbers and know at once that something is wrong. Three wires; install the DHT library before uploading. 2.4 GHz networks only.

| Part | Qty |
|---|---|
| NodeMCU V3 (ESP8266) | 1 |
| DHT11 | 1 |
| Breadboard | 1 |
| Jumper Cable | 3 |

Code with English comments: [`en/en.ino`](en/en.ino) · Libraries: DHT sensor library

Step-by-step guide and troubleshooting: [bluegrays.com](https://bluegrays.com/en/projects/esp8266-dht11-web-thermometer-d8596)
