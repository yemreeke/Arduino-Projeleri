# mBot ile Kare Çizen Robot: Döngüyle Dört Kenar

**[English](#english)** · [Makeblock mBot projeleri](../README.md) · Seviye: Başlangıç

<img src="kapak.webp" alt="mBot ile Kare Çizen Robot: Döngüyle Dört Kenar" width="560">

mBot'un kartındaki butona basınca robot yerde bir kare çizer: bir kenar boyunca düz gider, olduğu yerde sağa çeyrek tur döner ve bunu dört kez yineler. Sonunda başladığı yere döner. Ek parça gerekmez. Kenar uzunluğunu **SIDE_MS**, dönüş açısını **TURN_MS** süresi belirler.

## Malzemeler

| Parça | Adet |
|---|---|
| mBot (mCore) | 1 |

## Devre şeması

<img src="devre.webp" alt="Devre şeması" width="800">

## Kod

[`08-kare-cizen-robot.ino`](08-kare-cizen-robot.ino) · Kütüphaneler: [MakeBlock Drive Updated](https://github.com/nbourre/Makeblock-Libraries) 3.31.0

Adım adım anlatım ve sorun giderme: [bluegrays.com](https://bluegrays.com/tr/projeler/mbot-kare-cizen-robot-d8551) · [Video](https://www.youtube.com/watch?v=-dJ8anNSE9w)

---

## English

### mBot Square Drawing Robot: Four Sides with a Loop

Level: Beginner

Press the button on the mBot's board and the robot draws a square on the floor: it drives along one side, makes a quarter turn to the right on the spot and repeats this four times. It ends where it started. No extra parts are needed. The **SIDE_MS** time sets the side length and the **TURN_MS** time sets the turning angle.

| Part | Qty |
|---|---|
| mBot (mCore) | 1 |

Code with English comments: [`en/en.ino`](en/en.ino) · Libraries: [MakeBlock Drive Updated](https://github.com/nbourre/Makeblock-Libraries) 3.31.0

Step-by-step guide and troubleshooting: [bluegrays.com](https://bluegrays.com/en/projects/mbot-square-drawing-robot-d8551)
