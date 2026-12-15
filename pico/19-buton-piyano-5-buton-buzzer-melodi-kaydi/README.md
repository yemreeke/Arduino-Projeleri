# Raspberry Pi Pico Buton Piyano (5 Buton + Buzzer + Melodi Kaydı)

**[English](#english)** · [Raspberry Pi Pico projeleri](../README.md) · Seviye: Başlangıç

<img src="kapak.webp" alt="Raspberry Pi Pico Buton Piyano (5 Buton + Buzzer + Melodi Kaydı)" width="560">

Beş butonlu bir mini piyano, üstelik çaldığını hatırlıyor! Raspberry Pi Pico, beş butonla DO, RE, MI, FA ve SOL notalarını pasif buzzer'dan çalar; tuş basılı kaldıkça nota uzar. DO'yu 1 saniye basılı tut, melodini çal ve DO'yu yine basılı tut: Pico melodiyi geri çalar; notalar arasındaki 1,5 saniyeden uzun sessizlikleri 1,5 saniyeye kısaltır. Kayıt göstergesi kartın üstündeki LED, ek parça yok. PWM ile nota, debounce ve bloklamayan zamanlama tek projede.

## Malzemeler

| Parça | Adet |
|---|---|
| Raspberry Pi Pico W | 1 |
| Push buton | 5 |
| Buzzer | 1 |
| Breadboard | 1 |
| Jumper Kablo | 12 |

## Devre şeması

<img src="devre.webp" alt="Devre şeması" width="800">

## Kod

[`main.py`](main.py)

Adım adım anlatım ve sorun giderme: [bluegrays.com](https://bluegrays.com/tr/projects/raspberry-pi-pico-buton-piyano-5-buton-buzzer-melodi-kaydi-d8187) · [Video](https://www.youtube.com/watch?v=Mj2BVbeicNk)

---

## English

### Raspberry Pi Pico Button Piano (5 Buttons + Buzzer + Melody Recorder)

Level: Beginner

A five-key mini piano that remembers what you play! The Raspberry Pi Pico plays DO, RE, MI, FA and SOL on a passive buzzer from five buttons, and a note lasts as long as you hold its key. Hold DO for a second, play your tune, then hold DO again: the Pico plays it back, shortening silences longer than 1.5 seconds between notes to 1.5 seconds. The record indicator is the LED already on the board, so no extra parts. PWM notes, debouncing and non-blocking timing in one project.

| Part | Qty |
|---|---|
| Raspberry Pi Pico W | 1 |
| Push button | 5 |
| Buzzer | 1 |
| Breadboard | 1 |
| Jumper Cable | 12 |

Code with English comments: [`en/main.py`](en/main.py)

Step-by-step guide and troubleshooting: [bluegrays.com](https://bluegrays.com/en/projects/raspberry-pi-pico-button-piano-5-buttons-buzzer-melody-recorder-d8187)
