# mBot ile Gece Lambası: Işık Sensörüyle Karanlıkta Yanan LED

**[English](#english)** · [Makeblock mBot projeleri](../README.md) · Seviye: Başlangıç

<img src="kapak.webp" alt="mBot ile Gece Lambası: Işık Sensörüyle Karanlıkta Yanan LED" width="560">

mBot'un kartındaki ışık sensörü ortam ışığını ölçer. Ortam kararınca iki RGB LED sıcak beyaz yanar, aydınlanınca söner. Ek parça gerekmez. Yanma ve sönme eşikleri farklıdır (**300** ve **450**); bu yüzden lamba sınırda titremez. Ölçülen değer Seri Port'a yazılır.

## Malzemeler

| Parça | Adet |
|---|---|
| mBot (mCore) | 1 |

## Devre şeması

<img src="devre.webp" alt="Devre şeması" width="800">

## Kod

[`10-isik-sensoru-gece-lambasi.ino`](10-isik-sensoru-gece-lambasi.ino) · Kütüphaneler: [Makeblock-Libraries](https://github.com/Makeblock-official/Makeblock-Libraries)

Adım adım anlatım ve sorun giderme: [bluegrays.com](https://bluegrays.com/tr/projeler/mbot-isik-sensoru-gece-lambasi-d8553) · [Video](https://www.youtube.com/watch?v=CRDPHcKjHYg)

---

## English

### mBot Night Light: LEDs That Turn On in the Dark with the Light Sensor

Level: Beginner

The light sensor on the mBot's board measures the ambient light. When it gets dark the two RGB LEDs light up warm white; when it gets bright they go off. No extra parts are needed. The on and off limits differ (**300** and **450**), so the lamp does not flicker at the edge. The reading is printed to the Serial port.

| Part | Qty |
|---|---|
| mBot (mCore) | 1 |

Code with English comments: [`en/en.ino`](en/en.ino) · Libraries: [Makeblock-Libraries](https://github.com/Makeblock-official/Makeblock-Libraries)

Step-by-step guide and troubleshooting: [bluegrays.com](https://bluegrays.com/en/projects/mbot-light-sensor-night-light-d8553)
