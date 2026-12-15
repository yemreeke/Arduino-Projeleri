# ESP8266 Web Potansiyometre Göstergesi: Mili Çevir, Telefondaki İbre Canlı Dönsün

**[English](#english)** · [ESP8266 (NodeMCU) projeleri](../README.md) · Seviye: Başlangıç

<img src="kapak.webp" alt="ESP8266 Web Potansiyometre Göstergesi: Mili Çevir, Telefondaki İbre Canlı Dönsün" width="560">

Potansiyometreyi çevir, telefondaki **ibre** aynı anda dönsün. NodeMCU V3 evdeki Wi-Fi'ye bağlanır, potansiyometrenin konumunu kartın tek analog girişi **A0**'dan okur ve sayfada 0 ile 100 arasında bir gösterge olarak çizer. Sayfa yenilenmez: küçük bir betik değeri saniyede beş kez sorar. Wi-Fi açıkken A0 biraz titrer; kod okumaları **yumuşatarak** ibrenin sakin durmasını sağlar. Devrede yalnız bir potansiyometre var, direnç gerekmez. ESP8266 yalnız 2,4 GHz ağlara bağlanır.

## Malzemeler

| Parça | Adet |
|---|---|
| NodeMCU V3 (ESP8266) | 1 |
| Potansiyometre | 1 |
| Breadboard | 1 |
| Jumper Kablo | 4 |

## Devre şeması

<img src="devre.webp" alt="Devre şeması" width="800">

## Kod

[`15-web-potansiyometre-gostergesi.ino`](15-web-potansiyometre-gostergesi.ino)

Adım adım anlatım ve sorun giderme: [bluegrays.com](https://bluegrays.com/tr/projects/esp8266-web-potansiyometre-gostergesi-d8593) · [Video](https://www.youtube.com/watch?v=G4enF5yB2pY)

---

## English

### ESP8266 Web Potentiometer Gauge: Turn the Knob and the Needle on Your Phone Follows Live

Level: Beginner

Turn the potentiometer and the **needle** on your phone turns with it. The NodeMCU V3 joins your home Wi-Fi, reads the position of the potentiometer on **A0**, the only analog input of the board, and draws it on a page as a gauge from 0 to 100. The page never reloads: a small script asks for the value five times a second. A0 wobbles a little while the Wi-Fi is on; the code **smooths** the readings so the needle stays calm. The circuit is just a potentiometer, no resistor. 2.4 GHz networks only.

| Part | Qty |
|---|---|
| NodeMCU V3 (ESP8266) | 1 |
| Potentiometer | 1 |
| Breadboard | 1 |
| Jumper Cable | 4 |

Code with English comments: [`en/en.ino`](en/en.ino)

Step-by-step guide and troubleshooting: [bluegrays.com](https://bluegrays.com/en/projects/esp8266-web-potentiometer-gauge-d8593)
