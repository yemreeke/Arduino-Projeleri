# mBot ile Çizgide Dur: Siyah Çizgiyi Görünce Fren

**[English](#english)** · [Makeblock mBot projeleri](../README.md) · Seviye: Başlangıç

<img src="kapak.webp" alt="mBot ile Çizgide Dur: Siyah Çizgiyi Görünce Fren" width="560">

Butona basınca mBot düz ileri gider ve altındaki çizgi sensörü siyah bir çizgi görür görmez durur. Çizgi yoksa beş saniye sonra kendiliğinden durur. Çizgi sensörü **2** numaralı porta bağlıdır; çizgi için bir parça siyah bant yeter.

## Malzemeler

| Parça | Adet |
|---|---|
| mBot (mCore) | 1 |

## Devre şeması

<img src="devre.webp" alt="Devre şeması" width="800">

## Kod

[`15-cizgide-dur.ino`](15-cizgide-dur.ino) · Kütüphaneler: [MakeBlock Drive Updated](https://github.com/nbourre/Makeblock-Libraries) 3.31.0

Adım adım anlatım ve sorun giderme: [bluegrays.com](https://bluegrays.com/tr/projeler/mbot-cizgide-dur-d8577) · [Video](https://www.youtube.com/watch?v=rWYEDMlqKT8)

---

## English

### mBot Stop at the Line: Brake When It Sees Black Tape

Level: Beginner

Press the button and the mBot drives straight ahead, then stops as soon as the line sensor underneath sees a black line. Without a line it stops by itself after five seconds. The line sensor is in port **2**; a strip of black tape is all you need for the line.

| Part | Qty |
|---|---|
| mBot (mCore) | 1 |

Code with English comments: [`en/en.ino`](en/en.ino) · Libraries: [MakeBlock Drive Updated](https://github.com/nbourre/Makeblock-Libraries) 3.31.0

Step-by-step guide and troubleshooting: [bluegrays.com](https://bluegrays.com/en/projects/mbot-stop-at-the-line-d8577)
