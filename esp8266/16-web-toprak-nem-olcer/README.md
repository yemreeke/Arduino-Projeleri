# ESP8266 Web Toprak Nem Ölçer: Saksının Nemini Telefonda Gör, Sulama Zamanını Kaçırma

**[English](#english)** · [ESP8266 (NodeMCU) projeleri](../README.md) · Seviye: Başlangıç

<img src="kapak.webp" alt="ESP8266 Web Toprak Nem Ölçer: Saksının Nemini Telefonda Gör, Sulama Zamanını Kaçırma" width="560">

Saksıdaki toprağın nemini telefonundan gör; toprak kuruyunca sayfa **SULAMA ZAMANI** diye uyarsın. NodeMCU V3 evdeki Wi-Fi'ye bağlanır, kapasitif toprak nem sensörünü saniyede bir okur ve nemi **yüzde** olarak gösterir. Kuru ve ıslak değerleri iki sabitle kendi sensörüne göre ayarlarsın; uyarı eşiği de tek bir sayıdır. Sayfa yenilenmeden kendini günceller. Uygulama ya da üyelik gerekmez. ESP8266 yalnız 2,4 GHz ağlara bağlanır.

## Malzemeler

| Parça | Adet |
|---|---|
| NodeMCU V3 (ESP8266) | 1 |
| Toprak Nem Sensörü | 1 |
| Breadboard | 1 |
| Jumper Kablo | 3 |

## Devre şeması

<img src="devre.webp" alt="Devre şeması" width="800">

## Kod

[`16-web-toprak-nem-olcer.ino`](16-web-toprak-nem-olcer.ino)

Adım adım anlatım ve sorun giderme: [bluegrays.com](https://bluegrays.com/tr/projects/esp8266-web-toprak-nem-olcer-d8594) · [Video](https://www.youtube.com/watch?v=dMIKEdVOhgI)

---

## English

### ESP8266 Web Soil Moisture Meter: See the Moisture of Your Plant Pot on Your Phone and Know When to Water

Level: Beginner

See the moisture of the soil in your plant pot on your phone; when the soil gets dry the page warns **TIME TO WATER**. The NodeMCU V3 joins your home Wi-Fi, reads a capacitive soil moisture sensor once a second and shows the moisture as a **percentage**. You set the dry and wet values for your own sensor with two constants; the warning level is a single number too. The page updates itself without reloading. No app needed. The ESP8266 only joins 2.4 GHz networks.

| Part | Qty |
|---|---|
| NodeMCU V3 (ESP8266) | 1 |
| Soil Moisture Sensor | 1 |
| Breadboard | 1 |
| Jumper Cable | 3 |

Code with English comments: [`en/en.ino`](en/en.ino)

Step-by-step guide and troubleshooting: [bluegrays.com](https://bluegrays.com/en/projects/esp8266-web-soil-moisture-meter-d8594)
