# mBot ile Melodi Seçici: Butona Bas, Şarkıyı Değiştir

**[English](#english)** · [Makeblock mBot projeleri](../README.md) · Seviye: Başlangıç

<img src="kapak.webp" alt="mBot ile Melodi Seçici: Butona Bas, Şarkıyı Değiştir" width="560">

mBot'un kartındaki butona her basışta buzzer sıradaki melodiyi çalar. Üç kısa melodi var; üçüncüden sonra yeniden birinciye dönülür. Ek parça gerekmez. Melodiler tek bir tabloda durur: her satır bir melodi, her melodi sekiz vuruş. Melodi çalarken butona basmak bir şey değiştirmez, çünkü **tone** nota bitene kadar kodu bekletir.

## Malzemeler

| Parça | Adet |
|---|---|
| mBot (mCore) | 1 |

## Devre şeması

<img src="devre.webp" alt="Devre şeması" width="800">

## Kod

[`05-butonla-melodi-secici.ino`](05-butonla-melodi-secici.ino) · Kütüphaneler: [Makeblock-Libraries](https://github.com/Makeblock-official/Makeblock-Libraries)

Adım adım anlatım ve sorun giderme: [bluegrays.com](https://bluegrays.com/tr/projeler/mbot-butonla-melodi-secici-d8548) · [Video](https://www.youtube.com/watch?v=PuqRCVp7trQ)

---

## English

### mBot Melody Picker: Press the Button, Change the Tune

Level: Beginner

Every press of the button on the mBot's board makes the buzzer play the next melody. There are three short melodies; after the third it goes back to the first. No extra parts are needed. The melodies live in one table: one melody per row, eight beats each. Pressing the button while a melody plays changes nothing, because **tone** holds the code until the note is over.

| Part | Qty |
|---|---|
| mBot (mCore) | 1 |

Code with English comments: [`en/en.ino`](en/en.ino) · Libraries: [Makeblock-Libraries](https://github.com/Makeblock-official/Makeblock-Libraries)

Step-by-step guide and troubleshooting: [bluegrays.com](https://bluegrays.com/en/projects/mbot-button-melody-picker-d8548)
