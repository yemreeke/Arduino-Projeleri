# Deneyap Kart ile Mors Feneri: Seri Port'a Yazdığın Kelimeyi LED ile Mors Koduna Çevir

**[English](#english)** · [Deneyap Kart projeleri](../README.md) · Seviye: Başlangıç

<img src="kapak.webp" alt="Deneyap Kart ile Mors Feneri: Seri Port'a Yazdığın Kelimeyi LED ile Mors Koduna Çevir" width="560">

Deneyap Kart ile kendi Mors fenerini yap. Seri Port Ekranı'na bir kelime yaz, kartın üstündeki LED onu Mors koduyla yanıp söndürsün: nokta 0,2 saniye, çizgi 0,6 saniye. Harflerin ve kelimelerin arasındaki boşluklar da gerçek Mors zamanlamasına uyar. Seri Port Ekranı her harfin kodunu da yazar, SOS yazınca ... --- ... görürsün. Türkçe harfler en yakın düz harfe iner. Ek parça gerekmez, kart ve USB kablosu yeter.

## Malzemeler

| Parça | Adet |
|---|---|
| Deneyap Kart 1A v2 | 1 |

## Devre şeması

<img src="devre.webp" alt="Devre şeması" width="800">

## Kod

[`14-mors-feneri.ino`](14-mors-feneri.ino)

Adım adım anlatım ve sorun giderme: [bluegrays.com](https://bluegrays.com/tr/projeler/deneyap-kart-ile-mors-feneri-d8862)

---

## English

### Morse Code Lamp with the Deneyap Kart: Turn a Word from the Serial Monitor into LED Flashes

Level: Beginner

Build your own Morse code lamp with a Deneyap Kart. Type a word in the Serial Monitor and the LED on the board blinks it in Morse code: a dot is 0.2 seconds, a dash 0.6 seconds. The gaps between letters and words follow real Morse timing too. The Serial Monitor also shows the code of each letter, so SOS appears as ... --- ... Accented letters become the nearest plain letter. No extra parts, just the board and a USB cable.

| Part | Qty |
|---|---|
| Deneyap Kart 1A v2 | 1 |

Code with English comments: [`en/en.ino`](en/en.ino)

Step-by-step guide and troubleshooting: [bluegrays.com](https://bluegrays.com/en/projects/deneyap-kart-morse-code-lamp-d8862)
