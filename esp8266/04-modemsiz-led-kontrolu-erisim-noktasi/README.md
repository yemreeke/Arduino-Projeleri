# ESP8266 Modemsiz LED Kontrolü: NodeMCU Kendi Wi-Fi Ağını Kurar (Erişim Noktası)

**[English](#english)** · [ESP8266 (NodeMCU) projeleri](../README.md) · Seviye: Başlangıç

<img src="kapak.webp" alt="ESP8266 Modemsiz LED Kontrolü: NodeMCU Kendi Wi-Fi Ağını Kurar (Erişim Noktası)" width="560">

Modem ve internet olmadan telefonundan bir LED'i yönet. NodeMCU V3 kendi Wi-Fi ağını kurar (**BlueGrays-LED**); telefonu bu ağa bağlayıp tarayıcıda **192.168.4.1** adresini açarsın. Büyük düğme LED'i açıp kapatır, üç küçük düğme parlaklığı düşük, orta ve tam olarak ayarlar; en altta karta bağlı cihaz sayısı yazar. Bu ağda internet yoktur: telefon bağlıyken yalnız kartın sayfası açılır.

## Malzemeler

| Parça | Adet |
|---|---|
| NodeMCU V3 (ESP8266) | 1 |
| Led | 1 |
| Direnç (220 Ω) | 1 |
| Breadboard | 1 |
| Jumper Kablo | 2 |

## Devre şeması

<img src="devre.webp" alt="Devre şeması" width="800">

## Kod

[`04-modemsiz-led-kontrolu-erisim-noktasi.ino`](04-modemsiz-led-kontrolu-erisim-noktasi.ino)

Adım adım anlatım ve sorun giderme: [bluegrays.com](https://bluegrays.com/tr/projects/esp8266-modemsiz-led-kontrolu-erisim-noktasi-d8542) · [Video](https://www.youtube.com/watch?v=FRJoPqRoJRE)

---

## English

### ESP8266 Router-Free LED Control: the NodeMCU Opens Its Own Wi-Fi Network (Access Point)

Level: Beginner

Control an LED from your phone with no router and no internet. The NodeMCU V3 opens its own Wi-Fi network (**BlueGrays-LED**); join it with your phone and open **192.168.4.1** in the browser. The big button switches the LED on and off, three small buttons set the brightness to low, medium or full, and the bottom line shows how many devices are joined. This network has no internet: while the phone is on it, only the board's page opens.

| Part | Qty |
|---|---|
| NodeMCU V3 (ESP8266) | 1 |
| LED | 1 |
| Resistor (220 Ω) | 1 |
| Breadboard | 1 |
| Jumper Cable | 2 |

Code with English comments: [`en/en.ino`](en/en.ino)

Step-by-step guide and troubleshooting: [bluegrays.com](https://bluegrays.com/en/projects/esp8266-router-free-led-control-access-point-d8542)
