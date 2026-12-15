# ESP8266 Wi-Fi Sinyal Gücü Çubuğu: NodeMCU ve 5 LED ile Evde En İyi Wi-Fi Noktasını Bul

**[English](#english)** · [ESP8266 (NodeMCU) projeleri](../README.md) · Seviye: Başlangıç

<img src="kapak.webp" alt="ESP8266 Wi-Fi Sinyal Gücü Çubuğu: NodeMCU ve 5 LED ile Evde En İyi Wi-Fi Noktasını Bul" width="560">

Modemin sinyal gücünü beş LED'lik bir çubukta gör; telefondaki Wi-Fi simgesi gibi. NodeMCU V3 evdeki Wi-Fi'ye bağlanır, sinyali saniyede iki kez ölçer ve ulaşılan her seviye için bir LED yakar: **-90**, **-80**, **-70**, **-60** ve **-50 dBm**. Kartı taşınabilir şarj cihazına tak ve evde dolaş: ne kadar çok LED yanarsa o nokta o kadar iyidir. Kart ağı ararken ilk LED yanıp söner. Web sayfası yoktur. ESP8266 yalnız 2,4 GHz ağlara bağlanır.

## Malzemeler

| Parça | Adet |
|---|---|
| NodeMCU V3 (ESP8266) | 1 |
| Led | 5 |
| Direnç (220 Ω) | 5 |
| Breadboard | 1 |
| Jumper Kablo | 6 |

## Devre şeması

<img src="devre.webp" alt="Devre şeması" width="800">

## Kod

[`08-wifi-sinyal-cubugu.ino`](08-wifi-sinyal-cubugu.ino)

Adım adım anlatım ve sorun giderme: [bluegrays.com](https://bluegrays.com/tr/projeler/esp8266-wifi-sinyal-cubugu-d8558) · [Video](https://www.youtube.com/watch?v=x0B8HvrlF-Y)

---

## English

### ESP8266 Wi-Fi Signal Strength Bar: Find the Best Wi-Fi Spot at Home with a NodeMCU and 5 LEDs

Level: Beginner

See the signal strength of your router on a bar of five LEDs, like the Wi-Fi icon of a phone. The NodeMCU V3 joins your home Wi-Fi, measures the signal twice a second and lights one LED for every level reached: **-90**, **-80**, **-70**, **-60** and **-50 dBm**. Run the board from a power bank and walk around the house: the more LEDs light up, the better the spot. The first LED blinks while the board is looking for the network. There is no web page. The ESP8266 only joins 2.4 GHz networks.

| Part | Qty |
|---|---|
| NodeMCU V3 (ESP8266) | 1 |
| LED | 5 |
| Resistor (220 Ω) | 5 |
| Breadboard | 1 |
| Jumper Cable | 6 |

Code with English comments: [`en/en.ino`](en/en.ino)

Step-by-step guide and troubleshooting: [bluegrays.com](https://bluegrays.com/en/projects/esp8266-wifi-signal-strength-bar-d8558)
