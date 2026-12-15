# Deneyap Kart ile Beni Sula Saksısı: Toprak Nem Sensörü ve Kalibrasyonla Kuruyunca Yanıp Sönen LED

**[English](#english)** · [Deneyap Kart projeleri](../README.md) · Seviye: Orta

<img src="kapak.webp" alt="Deneyap Kart ile Beni Sula Saksısı: Toprak Nem Sensörü ve Kalibrasyonla Kuruyunca Yanıp Sönen LED" width="560">

Saksındaki çiçek susayınca sana haber versin. Toprak nem sensörünün modülünü Deneyap Kart'ın 3V3, GND ve A0 pinlerine bağla, çatal probu toprağa sok. Kart nemi yüzde olarak ölçer. Toprak kuruyunca RGB LED kırmızı yanıp söner, suladığında sakin yeşile döner. Kuru ve ıslak kalibrasyon değerlerini Seri Port Ekranı'ndan okuyup kendi sensörüne göre ayarlarsın.

## Malzemeler

| Parça | Adet |
|---|---|
| Deneyap Kart 1A v2 | 1 |
| Toprak Nem Sensörü | 1 |
| Jumper Kablo | 3 |

## Devre şeması

<img src="devre.webp" alt="Devre şeması" width="800">

## Kod

[`24-beni-sula-saksisi.ino`](24-beni-sula-saksisi.ino)

Adım adım anlatım ve sorun giderme: [bluegrays.com](https://bluegrays.com/tr/projects/deneyap-kart-ile-beni-sula-saksisi-d8872)

---

## English

### Water-Me Plant Pot with the Deneyap Kart: an LED That Blinks When the Soil Dries, with a Soil Moisture Sensor and Calibration

Level: Intermediate

Let the flower in your pot tell you when it is thirsty. Connect the module of the soil moisture sensor to the 3V3, GND and A0 pins of the Deneyap Kart and push the fork probe into the soil. The board measures the moisture as a percentage. When the soil dries out the RGB LED blinks red; after watering it turns calm green. You read the dry and wet calibration values in the Serial Monitor and set them for your own sensor.

| Part | Qty |
|---|---|
| Deneyap Kart 1A v2 | 1 |
| Soil Moisture Sensor | 1 |
| Jumper Cable | 3 |

Code with English comments: [`en/en.ino`](en/en.ino)

Step-by-step guide and troubleshooting: [bluegrays.com](https://bluegrays.com/en/projects/deneyap-kart-water-me-plant-pot-d8872)
