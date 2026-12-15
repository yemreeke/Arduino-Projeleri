# mBot ile Karanlık Alarmı: Işık Kesilince Öten Buzzer

**[English](#english)** · [Makeblock mBot projeleri](../README.md) · Seviye: Başlangıç

<img src="kapak.webp" alt="mBot ile Karanlık Alarmı: Işık Kesilince Öten Buzzer" width="560">

mBot'un kartındaki ışık sensörü ortam ışığını ölçer. Ortam kararınca buzzer aralıklı bip sesleriyle öter, aydınlanınca susar. Ek parça gerekmez. Başlama ve susma eşikleri farklıdır (**300** ve **450**); ölçülen değer Seri Port'a yazılır.

## Malzemeler

| Parça | Adet |
|---|---|
| mBot (mCore) | 1 |

## Devre şeması

<img src="devre.webp" alt="Devre şeması" width="800">

## Kod

[`11-karanlik-alarmi.ino`](11-karanlik-alarmi.ino) · Kütüphaneler: [Makeblock-Libraries](https://github.com/Makeblock-official/Makeblock-Libraries)

Adım adım anlatım ve sorun giderme: [bluegrays.com](https://bluegrays.com/tr/projeler/mbot-karanlik-alarmi-d8573) · [Video](https://www.youtube.com/watch?v=91BJmFk_qCU)

---

## English

### mBot Dark Alarm: A Buzzer That Sounds When the Light Goes Out

Level: Beginner

The light sensor on the mBot's board measures the ambient light. When it gets dark the buzzer sounds with repeated beeps; when it gets bright it goes quiet. No extra parts are needed. The start and stop limits differ (**300** and **450**); the reading is printed to the Serial port.

| Part | Qty |
|---|---|
| mBot (mCore) | 1 |

Code with English comments: [`en/en.ino`](en/en.ino) · Libraries: [Makeblock-Libraries](https://github.com/Makeblock-official/Makeblock-Libraries)

Step-by-step guide and troubleshooting: [bluegrays.com](https://bluegrays.com/en/projects/mbot-dark-alarm-d8573)
