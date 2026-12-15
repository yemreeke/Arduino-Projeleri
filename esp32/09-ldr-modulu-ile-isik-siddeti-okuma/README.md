# ESP32 LDR Modülü ile Işık Şiddeti Okuma

**[English](#english)** · [ESP32 projeleri](../README.md) · Seviye: Başlangıç

<img src="kapak.webp" alt="ESP32 LDR Modülü ile Işık Şiddeti Okuma" width="560">

LDR modülünün ham ADC değerini ve karanlık/aydınlık referanslarına göre hesaplanan göreli ışık yüzdesini Serial Monitor'da gerçek zamanlı izleme. Bu yüzde lux ölçümü değildir. Modülün kalibrasyon mantığını öğretir. Proje 10'un öncesinde yapılması ideal; çünkü eşik değerini belirlemek için kullanılır.

## Malzemeler

| Parça | Adet |
|---|---|
| ESP32 | 1 |
| LDR Işık Sensörü Modülü (LDR Modülü) | 1 |
| Breadboard | 1 |
| Jumper Kablo | 3 |

## Devre şeması

<img src="devre.webp" alt="Devre şeması" width="800">

## Kod

[`09-ldr-modulu-ile-isik-siddeti-okuma.ino`](09-ldr-modulu-ile-isik-siddeti-okuma.ino)

Adım adım anlatım ve sorun giderme: [bluegrays.com](https://bluegrays.com/tr/projects/esp32-ldr-modulu-ile-isik-siddeti-okuma) · [Video](https://www.youtube.com/watch?v=cOfwDx3dH2c)

---

## English

### Reading Light Intensity with the ESP32 LDR Module

Level: Beginner

Real-time monitoring of the LDR module's raw ADC value and relative light percentage calculated from dark and light reference values in the Serial Monitor. This percentage is not a lux measurement. Teaches the module’s calibration logic. It is ideal to complete this before Project 10, as it is used to determine the threshold value.

| Part | Qty |
|---|---|
| ESP32 | 1 |
| LDR Light Sensor Module (LDR module) | 1 |
| Breadboard | 1 |
| Jumper Cable | 3 |

Code with English comments: [`en/en.ino`](en/en.ino)

Step-by-step guide and troubleshooting: [bluegrays.com](https://bluegrays.com/en/projects/light-intensity-reading-with-esp32-ldr-module)
