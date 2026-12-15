# ESP8266 Web Yağmur Uyarısı: Yağmur Başlayınca Telefondaki Sayfa Haber Versin

**[English](#english)** · [ESP8266 (NodeMCU) projeleri](../README.md) · Seviye: Başlangıç

<img src="kapak.webp" alt="ESP8266 Web Yağmur Uyarısı: Yağmur Başlayınca Telefondaki Sayfa Haber Versin" width="560">

Yağmur sensörüne su damlasın, telefondaki sayfa **YAĞMUR VAR** desin. NodeMCU V3 evdeki Wi-Fi'ye bağlanır ve yağmur sensörünü iki saniyede bir denetler. Sensöre yalnız ölçüm anında güç verilir: sürekli akım taşıyan sensör plakası kısa sürede **paslanır**, bu yöntemle ömrü uzar. Sayfa yenilenmeden kendini günceller; yağmurun başladığı ve durduğu an Seri Port'a da yazılır. Uygulama ya da üyelik gerekmez. ESP8266 yalnız 2,4 GHz ağlara bağlanır.

## Malzemeler

| Parça | Adet |
|---|---|
| NodeMCU V3 (ESP8266) | 1 |
| Yağmur Sensörü Modülü | 1 |
| Breadboard | 1 |
| Jumper Kablo | 3 |

## Devre şeması

<img src="devre.webp" alt="Devre şeması" width="800">

## Kod

[`17-web-yagmur-uyarisi.ino`](17-web-yagmur-uyarisi.ino)

Adım adım anlatım ve sorun giderme: [bluegrays.com](https://bluegrays.com/tr/projects/esp8266-web-yagmur-uyarisi-d8595) · [Video](https://www.youtube.com/watch?v=L8y1IyjRmtM)

---

## English

### ESP8266 Web Rain Alert: The Page on Your Phone Tells You When It Starts to Rain

Level: Beginner

Let water drop on the rain sensor and the page on your phone says **IT IS RAINING**. The NodeMCU V3 joins your home Wi-Fi and checks a rain sensor every two seconds. The sensor only gets power at the moment of a measurement: a sensor plate that carries current all the time **corrodes** quickly, and this way it lasts much longer. The page updates itself without reloading; the moments the rain starts and stops are printed to the Serial port as well. No app needed. 2.4 GHz networks only.

| Part | Qty |
|---|---|
| NodeMCU V3 (ESP8266) | 1 |
| Rain Sensor Module | 1 |
| Breadboard | 1 |
| Jumper Cable | 3 |

Code with English comments: [`en/en.ino`](en/en.ino)

Step-by-step guide and troubleshooting: [bluegrays.com](https://bluegrays.com/en/projects/esp8266-web-rain-alert-d8595)
