# mBot ile Işığa Giden Robot: Ara, En Aydınlık Yöne Git

**[English](#english)** · [Makeblock mBot projeleri](../README.md) · Seviye: Orta

<img src="kapak.webp" alt="mBot ile Işığa Giden Robot: Ara, En Aydınlık Yöne Git" width="560">

mBot ışığı arar: olduğu yerde sekiz adımda tam tur döner, her adımda ışık sensörünü okur ve en aydınlık yöne doğru ilerler. Işığa çok yaklaşınca durur. Ek parça gerekmez; karanlık bir odada el feneriyle dene. Bir arama **8** adımdır, ışık değeri **600** sınırını geçince robot varmış sayılır.

## Malzemeler

| Parça | Adet |
|---|---|
| mBot (mCore) | 1 |

## Devre şeması

<img src="devre.webp" alt="Devre şeması" width="800">

## Kod

[`23-isiga-giden-robot.ino`](23-isiga-giden-robot.ino) · Kütüphaneler: [MakeBlock Drive Updated](https://github.com/nbourre/Makeblock-Libraries) 3.31.0

Adım adım anlatım ve sorun giderme: [bluegrays.com](https://bluegrays.com/tr/projeler/mbot-isiga-giden-robot-d8605) · [Video](https://www.youtube.com/watch?v=B5sQrO6SEcM)

---

## English

### mBot Light Seeking Robot: Search and Drive Toward the Brightest Spot

Level: Intermediate

The mBot looks for light: it turns a full circle on the spot in eight steps, reads the light sensor at every step and moves toward the brightest direction. When it gets very close to the light it stops. No extra parts are needed; try it in a dark room with a flashlight. One search is **8** steps, and the robot counts as arrived when the light value goes above **600**.

| Part | Qty |
|---|---|
| mBot (mCore) | 1 |

Code with English comments: [`en/en.ino`](en/en.ino) · Libraries: [MakeBlock Drive Updated](https://github.com/nbourre/Makeblock-Libraries) 3.31.0

Step-by-step guide and troubleshooting: [bluegrays.com](https://bluegrays.com/en/projects/mbot-light-seeking-robot-d8605)
