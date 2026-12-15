# Deneyap Kart ile Pil Ne Durumda? Li-Po Pil Gerilimini RGB LED ile Göster

**[English](#english)** · [Deneyap Kart projeleri](../README.md) · Seviye: Başlangıç

<img src="kapak.webp" alt="Deneyap Kart ile Pil Ne Durumda? Li-Po Pil Gerilimini RGB LED ile Göster" width="560">

Deneyap Kart 1A v2'ye bir Li-Po pil tak, kart pilin ne kadar dolu olduğunu söylesin. Kart pil gerilimini kendi içindeki ölçüm hattından okur: dolu ise LED yeşil, yarıya yakınsa sarı, bitmek üzereyse kırmızı yanar. Seri Port Ekranı'nda gerilimi milivolt olarak ve kaba bir yüzde olarak görürsün. Kablo bağlamaya gerek yok, pil kartın konnektörüne takılır. Pil ölçümü Kart 1A v2 ve Kart v2'de var.

## Malzemeler

| Parça | Adet |
|---|---|
| Deneyap Kart 1A v2 | 1 |
| LiPo Pil (3,7 V) | 1 |

## Devre şeması

<img src="devre.webp" alt="Devre şeması" width="800">

## Kod

[`19-pil-ne-durumda.ino`](19-pil-ne-durumda.ino)

Adım adım anlatım ve sorun giderme: [bluegrays.com](https://bluegrays.com/tr/projeler/deneyap-kart-ile-pil-ne-durumda-d8867)

---

## English

### Battery Check with the Deneyap Kart: Show the Li-Po Battery Voltage with the RGB LED

Level: Beginner

Plug a Li-Po battery into the Deneyap Kart 1A v2 and let the board tell you how full it is. The board reads the battery voltage through its own sense line: the LED is green when full, yellow around half and red when almost empty. The Serial Monitor shows the voltage in millivolts and a rough percentage. No wiring needed, the battery plugs into the board's connector. Battery sense exists on the Kart 1A v2 and Kart v2.

| Part | Qty |
|---|---|
| Deneyap Kart 1A v2 | 1 |
| LiPo Battery (3.7 V) | 1 |

Code with English comments: [`en/en.ino`](en/en.ino)

Step-by-step guide and troubleshooting: [bluegrays.com](https://bluegrays.com/en/projects/deneyap-kart-battery-check-d8867)
