# ESP8266 Web Hareket Göstergesi: PIR Sensörü Hareket Görünce Telefondaki Sayfa Kırmızıya Dönsün

**[English](#english)** · [ESP8266 (NodeMCU) projeleri](../README.md) · Seviye: Başlangıç

<img src="kapak.webp" alt="ESP8266 Web Hareket Göstergesi: PIR Sensörü Hareket Görünce Telefondaki Sayfa Kırmızıya Dönsün" width="560">

Sensörün önünden geç, telefondaki sayfa **kırmızıya** dönsün; kaçıncı hareket olduğunu ve saatini yazsın. NodeMCU V3 evdeki Wi-Fi'ye bağlanır ve bir **PIR** hareket sensörünü izler. Sayfa yenilenmeden, saniyede iki kez kendini günceller. Sensör açıldıktan sonra 30 saniye ısınır; bu sürede sayfa bunu söyler ve gelen sinyaller sayılmaz. Hareketler Seri Port'a da yazılır. Sensör 5 V ister ve gücünü VIN pininden alır. ESP8266 yalnız 2,4 GHz ağlara bağlanır.

## Malzemeler

| Parça | Adet |
|---|---|
| NodeMCU V3 (ESP8266) | 1 |
| PIR Hareket Sensörü | 1 |
| Breadboard | 1 |
| Jumper Kablo | 3 |

## Devre şeması

<img src="devre.webp" alt="Devre şeması" width="800">

## Kod

[`19-web-hareket-gostergesi-pir.ino`](19-web-hareket-gostergesi-pir.ino)

Adım adım anlatım ve sorun giderme: [bluegrays.com](https://bluegrays.com/tr/projeler/esp8266-web-hareket-gostergesi-pir-d8597) · [Video](https://www.youtube.com/watch?v=mx20VRIVX78)

---

## English

### ESP8266 Web Motion Indicator: The Page on Your Phone Turns Red When the PIR Sensor Sees Motion

Level: Beginner

Walk past the sensor and the page on your phone turns **red**, with the number of the motion and its time. The NodeMCU V3 joins your home Wi-Fi and watches a **PIR** motion sensor. The page updates itself twice a second without reloading. After power-up the sensor warms up for 30 seconds; the page says so and signals that arrive in that time do not count. Motions are printed to the Serial port too. The sensor needs 5 V and takes it from the VIN pin. 2.4 GHz networks only.

| Part | Qty |
|---|---|
| NodeMCU V3 (ESP8266) | 1 |
| PIR Motion Sensor | 1 |
| Breadboard | 1 |
| Jumper Cable | 3 |

Code with English comments: [`en/en.ino`](en/en.ino)

Step-by-step guide and troubleshooting: [bluegrays.com](https://bluegrays.com/en/projects/esp8266-web-motion-indicator-pir-d8597)
