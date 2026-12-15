# ESP32 Wi-Fi STA Bağlantısı (LCD Ekranlı)

**[English](#english)** · [ESP32 projeleri](../README.md) · Seviye: İleri

<img src="kapak.webp" alt="ESP32 Wi-Fi STA Bağlantısı (LCD Ekranlı)" width="560">

Bu projede ESP32'yi Station (STA) modunda evdeki Wi-Fi ağına güvenli ve hata toleranslı şekilde bağlıyoruz. SSID/şifreyi secrets.h dosyasına ayırarak Git'e sızmasını önlüyor, otomatik yeniden bağlanma mekanizması kuruyor, RSSI sinyal seviyesini ve IP adresini I2C LCD ekranda gösteriyoruz. Dahili LED durum göstergesi olarak çalışır. Üretim seviyesi bir bağlantı yöneticisidir.

## Malzemeler

| Parça | Adet |
|---|---|
| ESP32 (ESP32 DevKit V1) | 1 |
| I2C 2x16 LCD Ekran (16x2 I2C LCD (PCF8574)) | 1 |
| Jumper Kablo (M-F (LCD için)) | 4 |
| Breadboard | 1 |

## Devre şeması

<img src="devre.webp" alt="Devre şeması" width="800">

## Kod

[`14-wi-fi-sta-baglantisi-lcd-ekranli.ino`](14-wi-fi-sta-baglantisi-lcd-ekranli.ino) · Kütüphaneler: LiquidCrystal I2C

Adım adım anlatım ve sorun giderme: [bluegrays.com](https://bluegrays.com/tr/projects/esp32-wi-fi-sta-baglantisi-lcd-ekranli-d137) · [Video](https://www.youtube.com/watch?v=VIr987W8-p4)

---

## English

### ESP32 Wi-Fi STA Connection (with LCD Screen)

Level: Advanced

In this project, we connect the ESP32 to the home Wi-Fi network in Station (STA) mode in a secure, fault-tolerant manner. We store the SSID and password in a separate secrets.h file to prevent leaking to Git, set up an auto-reconnect mechanism, and display the RSSI signal level and IP address on an I2C LCD screen. The internal LED works as a status indicator. It is a production-grade connection manager.

| Part | Qty |
|---|---|
| ESP32 (ESP32 DevKit V1) | 1 |
| I2C 2x16 LCD Display (16x2 I2C LCD (PCF8574)) | 1 |
| Jumper Cable (M-F (for the LCD)) | 4 |
| Breadboard | 1 |

Code with English comments: [`en/en.ino`](en/en.ino) · Libraries: LiquidCrystal I2C

Step-by-step guide and troubleshooting: [bluegrays.com](https://bluegrays.com/en/projects/esp32-wi-fi-sta-connection-with-lcd-screen-d137)
