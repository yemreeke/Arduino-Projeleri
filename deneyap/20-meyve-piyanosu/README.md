# Deneyap Kart ile Meyve Piyanosu: Dokunmatik Pinler ve Pasif Buzzer ile Do Re Mi Fa

**[English](#english)** · [Deneyap Kart projeleri](../README.md) · Seviye: Orta

<img src="kapak.webp" alt="Deneyap Kart ile Meyve Piyanosu: Dokunmatik Pinler ve Pasif Buzzer ile Do Re Mi Fa" width="560">

Dört meyveyi bir piyanoya çevir. Her meyveyi bir jumper kabloyla Deneyap Kart'ın dokunmatik pinlerinden birine bağla, pasif buzzer'ı da D0 ile GND'ye tak. Bir meyveye dokununca o meyvenin notası çalar: Do, Re, Mi, Fa. Elini çekince ses susar. Kart açılırken her pinin dokunulmamış değerini ölçer. Seri Port Ekranı'nda çalan notanın frekansını görürsün. Kart G hariç 6 Deneyap kartında çalışır.

## Malzemeler

| Parça | Adet |
|---|---|
| Deneyap Kart 1A v2 | 1 |
| Buzzer | 1 |
| Jumper Kablo | 6 |

## Devre şeması

<img src="devre.webp" alt="Devre şeması" width="800">

## Kod

[`20-meyve-piyanosu.ino`](20-meyve-piyanosu.ino)

Adım adım anlatım ve sorun giderme: [bluegrays.com](https://bluegrays.com/tr/projects/deneyap-kart-ile-meyve-piyanosu-d8868)

---

## English

### Fruit Piano with the Deneyap Kart: C D E F with Touch Pins and a Passive Buzzer

Level: Intermediate

Turn four fruits into a piano. Connect each fruit to one of the Deneyap Kart touch pins with a jumper wire and plug a passive buzzer into D0 and GND. Touch a fruit and its note plays: C, D, E, F. Take your hand away and the sound stops. At startup the board measures the untouched value of each pin. The Serial Monitor shows the frequency of the note. Runs on 6 Deneyap boards, all except the Kart G.

| Part | Qty |
|---|---|
| Deneyap Kart 1A v2 | 1 |
| Buzzer | 1 |
| Jumper Cable | 6 |

Code with English comments: [`en/en.ino`](en/en.ino)

Step-by-step guide and troubleshooting: [bluegrays.com](https://bluegrays.com/en/projects/deneyap-kart-fruit-piano-d8868)
