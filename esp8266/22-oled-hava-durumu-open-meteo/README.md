# ESP8266 OLED Hava Durumu: Open-Meteo'dan Şehrinin Havası Simgeyle Ekranda

**[English](#english)** · [ESP8266 (NodeMCU) projeleri](../README.md) · Seviye: Orta

<img src="kapak.webp" alt="ESP8266 OLED Hava Durumu: Open-Meteo'dan Şehrinin Havası Simgeyle Ekranda" width="560">

NodeMCU V3 evdeki Wi-Fi'ye bağlanır, anahtar istemeyen **Open-Meteo** servisinden şehrinin anlık hava durumunu çeker ve 0,96 inç **OLED** ekranda gösterir: solda güneş, bulut, yağmur, kar, fırtına ya da sis simgesi, sağda büyük sıcaklık, altta nem ve rüzgâr. Hava **10 dakikada** bir yenilenir; istek başarısız olursa kart bir dakika sonra yeniden dener. Kodda İstanbul'un konumu hazır gelir. ESP8266 yalnız 2,4 GHz ağlara bağlanır.

## Malzemeler

| Parça | Adet |
|---|---|
| NodeMCU V3 (ESP8266) | 1 |
| 0.96 inç I2C OLED Ekran | 1 |
| Breadboard | 1 |
| Jumper Kablo | 4 |

## Devre şeması

<img src="devre.webp" alt="Devre şeması" width="800">

## Kod

[`22-oled-hava-durumu-open-meteo.ino`](22-oled-hava-durumu-open-meteo.ino) · Kütüphaneler: ArduinoJson, Adafruit GFX Library, Adafruit SSD1306

Adım adım anlatım ve sorun giderme: [bluegrays.com](https://bluegrays.com/tr/projeler/esp8266-oled-hava-durumu-open-meteo-d8613) · [Video](https://www.youtube.com/watch?v=ghBzqbFdK5s)

---

## English

### ESP8266 OLED Weather Display: Your City's Weather from Open-Meteo with an Icon

Level: Intermediate

The NodeMCU V3 joins your home Wi-Fi, fetches the current weather of your city from the keyless **Open-Meteo** service and shows it on a 0.96 inch **OLED**: a sun, cloud, rain, snow, storm or fog icon on the left, the big temperature on the right, the humidity and wind below. The weather is refreshed every **10 minutes**; after a failed request the board tries again a minute later. The location of Istanbul comes ready in the code. The ESP8266 only joins 2.4 GHz networks.

| Part | Qty |
|---|---|
| NodeMCU V3 (ESP8266) | 1 |
| 0.96 inch I2C OLED Display | 1 |
| Breadboard | 1 |
| Jumper Cable | 4 |

Code with English comments: [`en/en.ino`](en/en.ino) · Libraries: ArduinoJson, Adafruit GFX Library, Adafruit SSD1306

Step-by-step guide and troubleshooting: [bluegrays.com](https://bluegrays.com/en/projects/esp8266-oled-weather-display-open-meteo-d8613)
