# ESP32 RFID RC522 Kart Okuyucu (LCD Ekranlı)

**[English](#english)** · [ESP32 projeleri](../README.md) · Seviye: Orta

<img src="kapak.webp" alt="ESP32 RFID RC522 Kart Okuyucu (LCD Ekranlı)" width="560">

Bu projede MFRC522 tabanlı RC522 RFID modülünü ESP32'ye SPI üzerinden bağlayıp kart/etiket UID'sini okuyacağız. Kapı kilidi, üyelik sistemi ve giriş kontrolü gibi uygulamaların temelini oluşturur. Okunan UID'yi LCD ekranda göstereceğiz; bu sürümde yetkili kart listesiyle karşılaştırma yapılmaz. DİKKAT: RC522 sadece 3.3V ile çalışır, 5V verirseniz modül yanar!

## Malzemeler

| Parça | Adet |
|---|---|
| ESP32 (ESP32 DevKit V1) | 1 |
| RC522 RFID Modülü (+ kart/etiket) | 1 |
| I2C 2x16 LCD Ekran (16x2 I2C LCD (PCF8574)) | 1 |
| Jumper Kablo (M-F karışık) | 11 |
| Breadboard | 1 |

## Devre şeması

<img src="devre.webp" alt="Devre şeması" width="800">

## Kod

[`13-rfid-rc522-kart-okuyucu-lcd-ekranli.ino`](13-rfid-rc522-kart-okuyucu-lcd-ekranli.ino) · Kütüphaneler: LiquidCrystal I2C, MFRC522

Adım adım anlatım ve sorun giderme: [bluegrays.com](https://bluegrays.com/tr/projects/esp32-rfid-rc522-kart-okuyucu-lcd-ekranli-d133) · [Video](https://www.youtube.com/watch?v=qyi0P74YUVk)

---

## English

### ESP32 RFID RC522 Card Reader (with LCD)

Level: Intermediate

In this project, we will connect the MFRC522-based RC522 RFID module to the ESP32 via SPI and read the card/tag UID. This forms the basis for applications such as door locks, membership systems, and access control. We will display the read UID on an LCD screen; this version does not compare it with an authorized card list. WARNING: The RC522 operates only at 3.3V; supplying 5V will burn out the module!

| Part | Qty |
|---|---|
| ESP32 (ESP32 DevKit V1) | 1 |
| RC522 RFID Module (+ card/tag) | 1 |
| I2C 2x16 LCD Display (16x2 I2C LCD (PCF8574)) | 1 |
| Jumper Cable (M-F mixed) | 11 |
| Breadboard | 1 |

Code with English comments: [`en/en.ino`](en/en.ino) · Libraries: LiquidCrystal I2C, MFRC522

Step-by-step guide and troubleshooting: [bluegrays.com](https://bluegrays.com/en/projects/esp32-rfid-rc522-card-reader-with-lcd-d133)
