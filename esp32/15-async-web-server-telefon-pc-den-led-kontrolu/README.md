# ESP32 Async Web Server (LCD'de IP Göstergeli)

**[English](#english)** · [ESP32 projeleri](../README.md) · Seviye: İleri

<img src="kapak.webp" alt="ESP32 Async Web Server (LCD'de IP Göstergeli)" width="560">

Bu projede ESP32'yi aynı Wi-Fi ağındaki telefonunuzdan veya bilgisayarınızdan kontrol edebileceğiniz asenkron bir web sunucusuna dönüştürüyoruz. ESPAsyncWebServer kütüphanesi sayesinde sunucu birden fazla isteği aynı anda işleyebiliyor (klasik WebServer.h gibi tek istekte bloklamıyor). Tarayıcıdan ESP32'nin IP adresine bağlanıp ON/OFF butonlarına basarak (/on ve /off adresleri) GPIO 5'e bağlı LED'i açıp kapatabileceksiniz.

## Malzemeler

| Parça | Adet |
|---|---|
| ESP32 (ESP32 DevKit V1) | 1 |
| Led (5mm LED) | 1 |
| Direnç (220Ω) | 1 |
| Breadboard | 1 |
| Jumper Kablo (M-M ve M-F karışık) | 9 |
| I2C 2x16 LCD Ekran (16x2 I2C LCD (PCF8574)) | 1 |

## Devre şeması

<img src="devre.webp" alt="Devre şeması" width="800">

## Kod

[`15-async-web-server-telefon-pc-den-led-kontrolu.ino`](15-async-web-server-telefon-pc-den-led-kontrolu.ino) · Kütüphaneler: LiquidCrystal I2C, Async TCP, ESP Async WebServer

Adım adım anlatım ve sorun giderme: [bluegrays.com](https://bluegrays.com/tr/projeler/esp32-async-web-server-telefon-pc-den-led-kontrolu-d139) · [Video](https://www.youtube.com/watch?v=Bqo14hCXFAk)

---

## English

### ESP32 Asynchronous Web Server (with IP Display on LCD)

Level: Advanced

In this project, we’re turning the ESP32 into an asynchronous web server that you can control from your phone or computer on the same Wi-Fi network. Thanks to the ESPAsyncWebServer library, the server can process multiple requests simultaneously (unlike the classic WebServer.h, which blocks on a single request). You’ll be able to open the ESP32’s IP address in a browser and click the ON/OFF buttons (the /on and /off routes) to turn the LED connected to GPIO 5 on and off.

| Part | Qty |
|---|---|
| ESP32 (ESP32 DevKit V1) | 1 |
| LED (5mm LED) | 1 |
| Resistor (220Ω) | 1 |
| Breadboard | 1 |
| Jumper Cable (M-M and M-F mixed) | 9 |
| I2C 2x16 LCD Display (16x2 I2C LCD (PCF8574)) | 1 |

Code with English comments: [`en/en.ino`](en/en.ino) · Libraries: LiquidCrystal I2C, Async TCP, ESP Async WebServer

Step-by-step guide and troubleshooting: [bluegrays.com](https://bluegrays.com/en/projects/esp32-async-web-server-led-control-from-phone-pc-d139)
