# ESP32 HC-SR04 Ultrasonik Mesafe Ölçer

**[English](#english)** · [ESP32 projeleri](../README.md) · Seviye: Orta

<img src="kapak.webp" alt="ESP32 HC-SR04 Ultrasonik Mesafe Ölçer" width="560">

HC-SR04 ultrasonik sensör, gönderdiği ses dalgasının nesneye çarpıp geri dönme süresini (Time of Flight) ölçerek mesafe hesaplar. Bu projede ESP32 ile TRIG pinine 10 mikrosaniyelik darbe gönderip, ECHO pininden gelen yankı süresini pulseIn() ile okuyacağız. Hesaplanan mesafeyi cm cinsinden 16x2 I2C LCD'de göstereceğiz. HC-SR04 5V çalıştığı için ECHO pinine gerilim bölücü zorunludur: aksi halde ESP32'nin 3.3V GPIO'su zarar görür.

## Malzemeler

| Parça | Adet |
|---|---|
| ESP32 (ESP32 DevKit V1) | 1 |
| HC-SR04 Mesafe Sensörü | 1 |
| Direnç (1kΩ) | 1 |
| Direnç (2kΩ) | 1 |
| Breadboard | 1 |
| Jumper Kablo (Erkek-Erkek) | 6 |
| I2C 2x16 LCD Ekran | 1 |

## Devre şeması

<img src="devre.webp" alt="Devre şeması" width="800">

## Kod

[`10-hc-sr04-ultrasonik-mesafe-olcer.ino`](10-hc-sr04-ultrasonik-mesafe-olcer.ino) · Kütüphaneler: LiquidCrystal I2C

Adım adım anlatım ve sorun giderme: [bluegrays.com](https://bluegrays.com/tr/projects/esp32-hc-sr04-ultrasonik-mesafe-olcer-d126) · [Video](https://www.youtube.com/watch?v=uuPbdbAru8Y)

---

## English

### ESP32 HC-SR04 Ultrasonic Distance Sensor

Level: Intermediate

The HC-SR04 ultrasonic sensor measures distance by timing how long its sound pulse takes to bounce off an object and return (time of flight). In this project the ESP32 sends a 10-microsecond pulse to the TRIG pin and reads the echo time from the ECHO pin with pulseIn(). The distance is shown in cm on a 16x2 I2C LCD. The HC-SR04 runs on 5V, so the ECHO pin needs a voltage divider, or the ESP32's 3.3V GPIO gets damaged.

| Part | Qty |
|---|---|
| ESP32 (ESP32 DevKit V1) | 1 |
| HC-SR04 Distance Sensor | 1 |
| Resistor (1kΩ) | 1 |
| Resistor (2kΩ) | 1 |
| Breadboard | 1 |
| Jumper Cable (Male-male) | 6 |
| I2C 2x16 LCD Display | 1 |

Code with English comments: [`en/en.ino`](en/en.ino) · Libraries: LiquidCrystal I2C

Step-by-step guide and troubleshooting: [bluegrays.com](https://bluegrays.com/en/projects/esp32-hc-sr04-ultrasonic-distance-meter-d126)
