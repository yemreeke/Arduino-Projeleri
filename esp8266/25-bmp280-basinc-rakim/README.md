# ESP8266 Basınç ve Rakım Göstergesi: BMP280 ile Hava Basıncı ve Yükseklik OLED'de ve Telefonda

**[English](#english)** · [ESP8266 (NodeMCU) projeleri](../README.md) · Seviye: Orta

<img src="kapak.webp" alt="ESP8266 Basınç ve Rakım Göstergesi: BMP280 ile Hava Basıncı ve Yükseklik OLED'de ve Telefonda" width="560">

NodeMCU V3, **BMP280** sensörüyle hava basıncını ve sıcaklığı ölçer, basınçtan bulunduğun yüksekliği (**rakım**) hesaplar. Değerler 0,96 inç **OLED** ekranda görünür; aynı veriler ev Wi-Fi'sindeki bir web sayfasında iki saniyede bir yenilenir. Kartı merdivenle bir kat yukarı taşı, rakımın birkaç metre arttığını gör. OLED ve BMP280 aynı I2C hattını paylaşır. ESP8266 yalnız 2,4 GHz ağlara bağlanır.

## Malzemeler

| Parça | Adet |
|---|---|
| NodeMCU V3 (ESP8266) | 1 |
| BMP280 | 1 |
| 0.96 inç I2C OLED Ekran | 1 |
| Breadboard | 1 |
| Jumper Kablo | 8 |

## Devre şeması

<img src="devre.webp" alt="Devre şeması" width="800">

## Kod

[`25-bmp280-basinc-rakim.ino`](25-bmp280-basinc-rakim.ino) · Kütüphaneler: Adafruit GFX Library, Adafruit SSD1306, Adafruit BMP280 Library

Adım adım anlatım ve sorun giderme: [bluegrays.com](https://bluegrays.com/tr/projects/esp8266-bmp280-basinc-rakim-d8623) · [Video](https://www.youtube.com/watch?v=3hky26_YPLs)

---

## English

### ESP8266 Pressure and Altitude Meter: Air Pressure and Height with a BMP280 on an OLED and Your Phone

Level: Intermediate

The NodeMCU V3 measures the air pressure and the temperature with a **BMP280** sensor and works out your height (**altitude**) from the pressure. The values show up on a 0.96 inch **OLED**, and the same data is refreshed every two seconds on a web page in your home Wi-Fi. Carry the board up one floor and watch the altitude rise by a few metres. The OLED and the BMP280 share the same I2C bus. The ESP8266 only joins 2.4 GHz networks.

| Part | Qty |
|---|---|
| NodeMCU V3 (ESP8266) | 1 |
| BMP280 | 1 |
| 0.96 inch I2C OLED Display | 1 |
| Breadboard | 1 |
| Jumper Cable | 8 |

Code with English comments: [`en/en.ino`](en/en.ino) · Libraries: Adafruit GFX Library, Adafruit SSD1306, Adafruit BMP280 Library

Step-by-step guide and troubleshooting: [bluegrays.com](https://bluegrays.com/en/projects/esp8266-bmp280-pressure-altitude-meter-d8623)
