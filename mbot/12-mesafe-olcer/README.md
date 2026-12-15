# mBot ile Mesafe Ölçer: Ultrasonik Sensörle Santimetre

**[English](#english)** · [Makeblock mBot projeleri](../README.md) · Seviye: Başlangıç

<img src="kapak.webp" alt="mBot ile Mesafe Ölçer: Ultrasonik Sensörle Santimetre" width="560">

mBot'un önündeki ultrasonik sensör karşısındaki cismin uzaklığını ölçer ve sonucu Seri Port'a santimetre olarak yazar. Önünde bir şey yoksa üç çizgi yazılır. Ek parça gerekmez. Sensör **3** numaralı porta bağlıdır; ölçüm saniyede yaklaşık beş kez yinelenir.

## Malzemeler

| Parça | Adet |
|---|---|
| mBot (mCore) | 1 |

## Devre şeması

<img src="devre.webp" alt="Devre şeması" width="800">

## Kod

[`12-mesafe-olcer.ino`](12-mesafe-olcer.ino) · Kütüphaneler: [Makeblock-Libraries](https://github.com/Makeblock-official/Makeblock-Libraries)

Adım adım anlatım ve sorun giderme: [bluegrays.com](https://bluegrays.com/tr/projeler/mbot-mesafe-olcer-d8574) · [Video](https://www.youtube.com/watch?v=eE40CgF5-nA)

---

## English

### mBot Distance Meter: Centimeters with the Ultrasonic Sensor

Level: Beginner

The ultrasonic sensor at the front of the mBot measures how far away the object in front of it is and prints the result to the Serial port in centimeters. With nothing in front, three dashes are printed. No extra parts are needed. The sensor is plugged into port **3**; the measurement repeats about five times a second.

| Part | Qty |
|---|---|
| mBot (mCore) | 1 |

Code with English comments: [`en/en.ino`](en/en.ino) · Libraries: [Makeblock-Libraries](https://github.com/Makeblock-official/Makeblock-Libraries)

Step-by-step guide and troubleshooting: [bluegrays.com](https://bluegrays.com/en/projects/mbot-distance-meter-d8574)
