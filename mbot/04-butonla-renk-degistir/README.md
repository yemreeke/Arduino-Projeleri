# mBot ile Butonla Renk Değiştir: Her Basışta Yeni Renk

**[English](#english)** · [Makeblock mBot projeleri](../README.md) · Seviye: Başlangıç

<img src="kapak.webp" alt="mBot ile Butonla Renk Değiştir: Her Basışta Yeni Renk" width="560">

mBot'un kartındaki butona her basışta iki RGB LED sıradaki renge geçer: kırmızı, yeşil, mavi, sarı, mor, turkuaz, beyaz ve sönük. Butonu basılı tutmak rengi yeniden değiştirmez; her basış tek adım ilerletir. Ek parça gerekmez. Buton **A7** pininden analog okunur: basılıyken değer 0'a yakındır, bırakılınca 1023'e çıkar.

## Malzemeler

| Parça | Adet |
|---|---|
| mBot (mCore) | 1 |

## Devre şeması

<img src="devre.webp" alt="Devre şeması" width="800">

## Kod

[`04-butonla-renk-degistir.ino`](04-butonla-renk-degistir.ino) · Kütüphaneler: [Makeblock-Libraries](https://github.com/Makeblock-official/Makeblock-Libraries)

Adım adım anlatım ve sorun giderme: [bluegrays.com](https://bluegrays.com/tr/projeler/mbot-butonla-renk-degistir-d8547) · [Video](https://www.youtube.com/watch?v=MfNlAoky0ks)

---

## English

### Change Colors with the mBot Button: A New Color on Every Press

Level: Beginner

Every press of the button on the mBot's board moves the two RGB LEDs to the next color: red, green, blue, yellow, purple, cyan, white and off. Holding the button does not change the color again; one press is one step. No extra parts are needed. The button is read as an analog value on pin **A7**: close to 0 while pressed, up at 1023 when released.

| Part | Qty |
|---|---|
| mBot (mCore) | 1 |

Code with English comments: [`en/en.ino`](en/en.ino) · Libraries: [Makeblock-Libraries](https://github.com/Makeblock-official/Makeblock-Libraries)

Step-by-step guide and troubleshooting: [bluegrays.com](https://bluegrays.com/en/projects/mbot-button-color-changer-d8547)
