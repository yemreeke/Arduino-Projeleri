# Raspberry Pi Pico Mini Hava İstasyonu (DHT22 + OLED Grafik)

**[English](#english)** · [Raspberry Pi Pico projeleri](../README.md) · Seviye: Orta

<img src="kapak.webp" alt="Raspberry Pi Pico Mini Hava İstasyonu (DHT22 + OLED Grafik)" width="560">

Odanın sıcaklığı son iki dakikada nasıl değişti? Raspberry Pi Pico, DHT22 sensörüyle sıcaklığı ve nemi 2 saniyede bir ölçer; 0.96 inç OLED ekranda değeri büyük rakamlarla, altında da son 60 ölçümün çizgi grafiğini gösterir. Ok işareti eğilimi verir, sıcaklık ve nem sayfaları 4 saniyede bir değişir. OLED sürücüsü kodun içinde: kütüphane kurmadan tek dosya.

## Malzemeler

| Parça | Adet |
|---|---|
| Raspberry Pi Pico W | 1 |
| DHT22 | 1 |
| 0.96 inç I2C OLED Ekran | 1 |
| Breadboard | 1 |
| Jumper Kablo | 7 |

## Devre şeması

<img src="devre.webp" alt="Devre şeması" width="800">

## Kod

[`main.py`](main.py)

Adım adım anlatım ve sorun giderme: [bluegrays.com](https://bluegrays.com/tr/projects/raspberry-pi-pico-mini-hava-istasyonu-dht22-oled-grafik-d8191) · [Video](https://www.youtube.com/watch?v=o-WVy5ZbrCM)

---

## English

### Raspberry Pi Pico Mini Weather Station (DHT22 + OLED Chart)

Level: Intermediate

How has your room's temperature changed over the last two minutes? The Raspberry Pi Pico reads temperature and humidity from a DHT22 every 2 seconds and shows the value in big digits on a 0.96 inch OLED, with a line chart of the last 60 readings below. An arrow shows the trend and the temperature and humidity pages swap every 4 seconds. The OLED driver is built into the code: one file, no libraries.

| Part | Qty |
|---|---|
| Raspberry Pi Pico W | 1 |
| DHT22 | 1 |
| 0.96 inch I2C OLED Display | 1 |
| Breadboard | 1 |
| Jumper Cable | 7 |

Code with English comments: [`en/main.py`](en/main.py)

Step-by-step guide and troubleshooting: [bluegrays.com](https://bluegrays.com/en/projects/raspberry-pi-pico-mini-weather-station-dht22-oled-chart-d8191)
