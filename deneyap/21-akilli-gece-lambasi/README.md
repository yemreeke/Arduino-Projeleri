# Deneyap Kart ile Akıllı Gece Lambası: LDR Modülüyle Karanlıkta Yumuşakça Yanan LED

**[English](#english)** · [Deneyap Kart projeleri](../README.md) · Seviye: Başlangıç

<img src="kapak.webp" alt="Deneyap Kart ile Akıllı Gece Lambası: LDR Modülüyle Karanlıkta Yumuşakça Yanan LED" width="560">

Oda kararınca kendiliğinden yanan bir gece lambası yap. LDR ışık sensörü modülünü Deneyap Kart'ın 3V3, GND ve A0 pinlerine bağla. Kart ortamın ne kadar karanlık olduğunu ölçer; karanlık eşiği geçince RGB LED sıcak beyaz renkte yavaşça yanar, ortam aydınlanınca yavaşça söner. İki ayrı eşik sayesinde alacakaranlıkta lamba titremez. Seri Port Ekranı'nda karanlık değerini görürsün.

## Malzemeler

| Parça | Adet |
|---|---|
| Deneyap Kart 1A v2 | 1 |
| LDR Işık Sensörü Modülü | 1 |
| Jumper Kablo | 3 |

## Devre şeması

<img src="devre.webp" alt="Devre şeması" width="800">

## Kod

[`21-akilli-gece-lambasi.ino`](21-akilli-gece-lambasi.ino)

Adım adım anlatım ve sorun giderme: [bluegrays.com](https://bluegrays.com/tr/projects/deneyap-kart-ile-akilli-gece-lambasi-d8869)

---

## English

### Smart Night Lamp with the Deneyap Kart: an LED That Fades On in the Dark with an LDR Module

Level: Beginner

Build a night lamp that turns itself on when the room gets dark. Connect the LDR light sensor module to the 3V3, GND and A0 pins of the Deneyap Kart. The board measures how dark it is; when the darkness passes a threshold, the RGB LED slowly lights up in warm white and slowly fades when it gets bright again. Two separate thresholds keep the lamp from flickering at dusk. The Serial Monitor shows the darkness value.

| Part | Qty |
|---|---|
| Deneyap Kart 1A v2 | 1 |
| LDR Light Sensor Module | 1 |
| Jumper Cable | 3 |

Code with English comments: [`en/en.ino`](en/en.ino)

Step-by-step guide and troubleshooting: [bluegrays.com](https://bluegrays.com/en/projects/deneyap-kart-smart-night-lamp-d8869)
