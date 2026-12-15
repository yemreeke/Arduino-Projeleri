# ESP32 MQ-2 Gaz/Duman Dedektörü Alarmı

**[English](#english)** · [ESP32 projeleri](../README.md) · Seviye: Orta

<img src="kapak.webp" alt="ESP32 MQ-2 Gaz/Duman Dedektörü Alarmı" width="560">

Bu projede MQ-2 gaz sensörü modülü ile yanıcı gaz (LPG, metan, propan) ve duman tespiti yapılır; tespit anında pasif buzzer üzerinden siren benzeri bir alarm sesi çalınır. Sensörün dijital eşik çıkışı (DO) ESP32'nin GPIO 4 pinine bağlanır; gaz ya da duman eşik değeri aştığında DO LOW olur ve alarm tetiklenir. Hassasiyet modül üzerindeki potansiyometre ile ayarlanır. Pasif buzzer tone() fonksiyonu ile sürülerek iki frekans arasında geçişli siren efekti üretilir.

## Malzemeler

| Parça | Adet |
|---|---|
| ESP32 (ESP32 DevKit V1) | 1 |
| Gaz Sensörü (MQ-2) | 1 |
| Buzzer (Pasif Buzzer 5V) | 1 |
| Breadboard | 1 |
| Jumper Kablo (M-M ve M-F karışık) | 8 |
| Led (Kırmızı 5mm) | 1 |
| Direnç (220Ω) | 1 |
| Direnç (1 kΩ, 2 kΩ) | 2 |

## Devre şeması

<img src="devre.webp" alt="Devre şeması" width="800">

## Kod

[`12-mq2-gaz-duman-dedektoru-alarmi.ino`](12-mq2-gaz-duman-dedektoru-alarmi.ino)

Adım adım anlatım ve sorun giderme: [bluegrays.com](https://bluegrays.com/tr/projects/esp32-mq2-gaz-duman-dedektoru-alarmi-d132) · [Video](https://www.youtube.com/watch?v=MSVKmDY1f6I)

---

## English

### ESP32 MQ-2 Gas/Smoke Detector Alarm

Level: Intermediate

In this project, combustible gas (LPG, methane, propane) and smoke detection is performed using an MQ-2 gas sensor module, and a siren-like alarm is played through a passive buzzer upon detection. The sensor's digital threshold output (DO) is connected to GPIO 4 on the ESP32; when gas or smoke exceeds the threshold, DO goes LOW and the alarm is triggered. Sensitivity is adjusted via the module's potentiometer. The passive buzzer is driven using tone() to produce a two-frequency siren effect.

| Part | Qty |
|---|---|
| ESP32 (ESP32 DevKit V1) | 1 |
| Gas Sensor (MQ-2) | 1 |
| Buzzer (Passive buzzer 5V) | 1 |
| Breadboard | 1 |
| Jumper Cable (M-M and M-F mixed) | 8 |
| LED (Red 5mm) | 1 |
| Resistor (220Ω) | 1 |
| Resistor (1 kΩ, 2 kΩ) | 2 |

Code with English comments: [`en/en.ino`](en/en.ino)

Step-by-step guide and troubleshooting: [bluegrays.com](https://bluegrays.com/en/projects/esp32-mq2-gas-smoke-detector-alarm-d132)
