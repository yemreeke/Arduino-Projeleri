# Deneyap Kart ile Yağmur Habercisi: Yağmur Sensörü ve Buzzer ile İlk Damlada Çamaşırları Topla Uyarısı

**[English](#english)** · [Deneyap Kart projeleri](../README.md) · Seviye: Başlangıç

<img src="kapak.webp" alt="Deneyap Kart ile Yağmur Habercisi: Yağmur Sensörü ve Buzzer ile İlk Damlada Çamaşırları Topla Uyarısı" width="560">

Balkondaki çamaşırları yağmurdan kurtar. Yağmur sensörü modülünü Deneyap Kart'ın 3V3, GND ve A0 pinlerine, buzzer'ı D0 ile GND'ye bağla, plakayı dışarı koy. Kart açılışta plakanın kuru değerini ölçer. İlk damla düşünce buzzer üç kez öter ve RGB LED mavi yanar; yağmur sürdükçe dakikada bir hatırlatır. Seri Port Ekranı'nda sensör değerini görürsün.

## Malzemeler

| Parça | Adet |
|---|---|
| Deneyap Kart 1A v2 | 1 |
| Yağmur Sensörü Modülü | 1 |
| Buzzer | 1 |
| Jumper Kablo | 5 |

## Devre şeması

<img src="devre.webp" alt="Devre şeması" width="800">

## Kod

[`25-yagmur-habercisi.ino`](25-yagmur-habercisi.ino)

Adım adım anlatım ve sorun giderme: [bluegrays.com](https://bluegrays.com/tr/projeler/deneyap-kart-ile-yagmur-habercisi-d8873)

---

## English

### Rain Alarm with the Deneyap Kart: a Bring-In-the-Laundry Warning at the First Drop with a Rain Sensor and a Buzzer

Level: Beginner

Save the laundry on the balcony from the rain. Connect the rain sensor module to the 3V3, GND and A0 pins of the Deneyap Kart and the buzzer to D0 and GND, then put the plate outside. At startup the board measures the plate's dry value. When the first drop lands, the buzzer beeps three times and the RGB LED turns blue; while it keeps raining it reminds you once a minute. The Serial Monitor shows the sensor value.

| Part | Qty |
|---|---|
| Deneyap Kart 1A v2 | 1 |
| Rain Sensor Module | 1 |
| Buzzer | 1 |
| Jumper Cable | 5 |

Code with English comments: [`en/en.ino`](en/en.ino)

Step-by-step guide and troubleshooting: [bluegrays.com](https://bluegrays.com/en/projects/deneyap-kart-rain-alarm-d8873)
