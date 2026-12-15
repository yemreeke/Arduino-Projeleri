# ESP8266 Wi-Fi Ağ Tarayıcı: NodeMCU ile Çevredeki Ağları Sinyal Gücüne Göre Listele

**[English](#english)** · [ESP8266 (NodeMCU) projeleri](../README.md) · Seviye: Başlangıç

<img src="kapak.webp" alt="ESP8266 Wi-Fi Ağ Tarayıcı: NodeMCU ile Çevredeki Ağları Sinyal Gücüne Göre Listele" width="560">

NodeMCU'yu bir Wi-Fi tarayıcısına çevir. Kart çevredeki ağları bulur, sinyal gücüne göre sıralar ve Seri Port Ekranı'nda listeler: çubuk grafik, yüzde, **dBm**, kanal, ağ adı ve şifreli mi açık mı. Kart üstü mavi LED en güçlü ağın sinyaline göre hızlı ya da yavaş yanıp söner, tarama 10 saniyede bir yenilenir. Ek parça ve Wi-Fi şifresi gerekmez. ESP8266 yalnız **2,4 GHz** ağları görür.

## Malzemeler

| Parça | Adet |
|---|---|
| NodeMCU V3 (ESP8266) | 1 |

## Devre şeması

<img src="devre.webp" alt="Devre şeması" width="800">

## Kod

[`02-wifi-ag-tarayici.ino`](02-wifi-ag-tarayici.ino)

Adım adım anlatım ve sorun giderme: [bluegrays.com](https://bluegrays.com/tr/projects/esp8266-wifi-ag-tarayici-d8539) · [Video](https://www.youtube.com/watch?v=HUznhklhafk)

---

## English

### ESP8266 Wi-Fi Network Scanner: List Nearby Networks by Signal Strength with a NodeMCU

Level: Beginner

Turn a NodeMCU into a Wi-Fi scanner. The board finds the networks around it, sorts them by signal strength and lists them in the Serial Monitor: a bar chart, percent, **dBm**, channel, network name and whether it is secured or open. The blue onboard LED blinks fast or slow to match the strongest network, and the scan repeats every 10 seconds. No extra parts and no Wi-Fi password needed. The ESP8266 only sees **2.4 GHz** networks.

| Part | Qty |
|---|---|
| NodeMCU V3 (ESP8266) | 1 |

Code with English comments: [`en/en.ino`](en/en.ino)

Step-by-step guide and troubleshooting: [bluegrays.com](https://bluegrays.com/en/projects/esp8266-wifi-network-scanner-d8539)
