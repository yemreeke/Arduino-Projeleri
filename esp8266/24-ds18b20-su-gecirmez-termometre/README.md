# ESP8266 Su Geçirmez Termometre: DS18B20 Probuyla Çayın, Akvaryumun ve Banyo Suyunun Sıcaklığı OLED'de ve Telefonda

**[English](#english)** · [ESP8266 (NodeMCU) projeleri](../README.md) · Seviye: Orta

<img src="kapak.webp" alt="ESP8266 Su Geçirmez Termometre: DS18B20 Probuyla Çayın, Akvaryumun ve Banyo Suyunun Sıcaklığı OLED'de ve Telefonda" width="560">

NodeMCU V3, su geçirmez **DS18B20** probuyla sıvıların sıcaklığını ölçer: çay, akvaryum, banyo suyu ya da buzdolabındaki bir bardak su. Sıcaklık 0,96 inç **OLED** ekranda büyük rakamlarla görünür; altında açılıştan beri ölçülen en düşük ve en yüksek değer durur. Aynı veriler ev Wi-Fi'sindeki bir web sayfasında her saniye yenilenir. Probun veri teli 4,7 kΩ dirençle 3V3'e bağlanır.

## Malzemeler

| Parça | Adet |
|---|---|
| NodeMCU V3 (ESP8266) | 1 |
| DS18B20 | 1 |
| Direnç (4.7 kΩ) | 1 |
| 0.96 inç I2C OLED Ekran | 1 |
| Breadboard | 1 |
| Jumper Kablo | 7 |

## Devre şeması

<img src="devre.webp" alt="Devre şeması" width="800">

## Kod

[`24-ds18b20-su-gecirmez-termometre.ino`](24-ds18b20-su-gecirmez-termometre.ino) · Kütüphaneler: Adafruit GFX Library, Adafruit SSD1306, OneWire, DallasTemperature

Adım adım anlatım ve sorun giderme: [bluegrays.com](https://bluegrays.com/tr/projeler/esp8266-ds18b20-su-gecirmez-termometre-d8622) · [Video](https://www.youtube.com/watch?v=WoaSolWMBhg)

---

## English

### ESP8266 Waterproof Thermometer: Tea, Aquarium and Bath Water Temperature with a DS18B20 Probe on an OLED and Your Phone

Level: Intermediate

The NodeMCU V3 measures the temperature of liquids with a waterproof **DS18B20** probe: tea, an aquarium, bath water or a glass of water in the fridge. The temperature shows up in big digits on a 0.96 inch **OLED**, with the lowest and the highest value since start-up below it. The same data is refreshed every second on a web page in your home Wi-Fi. The probe's data wire is tied to 3V3 through a 4.7 kΩ resistor.

| Part | Qty |
|---|---|
| NodeMCU V3 (ESP8266) | 1 |
| DS18B20 | 1 |
| Resistor (4.7 kΩ) | 1 |
| 0.96 inch I2C OLED Display | 1 |
| Breadboard | 1 |
| Jumper Cable | 7 |

Code with English comments: [`en/en.ino`](en/en.ino) · Libraries: Adafruit GFX Library, Adafruit SSD1306, OneWire, DallasTemperature

Step-by-step guide and troubleshooting: [bluegrays.com](https://bluegrays.com/en/projects/esp8266-ds18b20-waterproof-thermometer-d8622)
