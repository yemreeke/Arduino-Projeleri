# mBot ile Işıktan Kaçan Robot: Gece Kuşu

**[English](#english)** · [Makeblock mBot projeleri](../README.md) · Seviye: Orta

<img src="kapak.webp" alt="mBot ile Işıktan Kaçan Robot: Gece Kuşu" width="560">

mBot bir gece kuşu gibi davranır: karanlıkta bekler, önüne el feneri tutulup ışık artınca arkasını döner ve ışık azalana kadar kaçar, sonra yeniden ışığa döner. Ek parça gerekmez; karanlık bir odada el feneriyle dene. Işık değeri **450** sınırını geçince kaçar, **300** altına inince durur.

## Malzemeler

| Parça | Adet |
|---|---|
| mBot (mCore) | 1 |

## Devre şeması

<img src="devre.webp" alt="Devre şeması" width="800">

## Kod

[`24-isiktan-kacan-robot.ino`](24-isiktan-kacan-robot.ino) · Kütüphaneler: [Makeblock-Libraries](https://github.com/Makeblock-official/Makeblock-Libraries)

Adım adım anlatım ve sorun giderme: [bluegrays.com](https://bluegrays.com/tr/projects/mbot-isiktan-kacan-robot-d8608) · [Video](https://www.youtube.com/watch?v=kJgQGvN-T4E)

---

## English

### mBot Light Avoiding Robot: The Night Owl

Level: Intermediate

The mBot behaves like a night owl: it waits in the dark, and when a flashlight is held in front of it and the light rises, it turns around and runs away until the light drops, then turns back toward the light. No extra parts are needed; try it in a dark room with a flashlight. It runs when the light value goes above **450** and stops below **300**.

| Part | Qty |
|---|---|
| mBot (mCore) | 1 |

Code with English comments: [`en/en.ino`](en/en.ino) · Libraries: [Makeblock-Libraries](https://github.com/Makeblock-official/Makeblock-Libraries)

Step-by-step guide and troubleshooting: [bluegrays.com](https://bluegrays.com/en/projects/mbot-light-avoiding-robot-d8608)
