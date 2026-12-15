# Deneyap Kart ile Dokun Yansın: Dokunmatik Pin ve Alüminyum Folyo ile LED

**[English](#english)** · [Deneyap Kart projeleri](../README.md) · Seviye: Başlangıç

<img src="kapak.webp" alt="Deneyap Kart ile Dokun Yansın: Dokunmatik Pin ve Alüminyum Folyo ile LED" width="560">

Bir jumper kablo ve bir parça alüminyum folyoyla Deneyap Kart'a dokunmatik düğme yap. Kablonun bir ucu A0 pinine (dokunmatik T0), öbür ucu folyoya gider. Folyoya dokununca kartın LED'i yanar, elini çekince söner. Kart açılırken folyonun dokunulmamış değerini ölçer, dokunuşu bu değerden sapmayla anlar. Kart G hariç 6 Deneyap kartında çalışır.

## Malzemeler

| Parça | Adet |
|---|---|
| Deneyap Kart 1A v2 | 1 |
| Jumper Kablo | 1 |

## Devre şeması

<img src="devre.webp" alt="Devre şeması" width="800">

## Kod

[`08-dokun-yansin.ino`](08-dokun-yansin.ino)

Adım adım anlatım ve sorun giderme: [bluegrays.com](https://bluegrays.com/tr/projeler/deneyap-kart-ile-dokun-yansin-d8856)

---

## English

### Touch to Light with the Deneyap Kart: LED with a Touch Pin and Aluminium Foil

Level: Beginner

Make a touch button for the Deneyap Kart with a jumper wire and a piece of aluminium foil. One end of the wire goes into pin A0 (touch T0), the other end to the foil. Touch the foil and the board's LED turns on, take your hand away and it turns off. At startup the board measures the untouched value of the foil and detects a touch by how far the value moves from it. Runs on 6 Deneyap boards, all except the Kart G.

| Part | Qty |
|---|---|
| Deneyap Kart 1A v2 | 1 |
| Jumper Cable | 1 |

Code with English comments: [`en/en.ino`](en/en.ino)

Step-by-step guide and troubleshooting: [bluegrays.com](https://bluegrays.com/en/projects/deneyap-kart-touch-to-light-d8856)
