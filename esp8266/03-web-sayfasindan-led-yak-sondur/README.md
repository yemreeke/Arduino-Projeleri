# ESP8266 Web Sayfasından LED Yak Söndür: NodeMCU ile Telefondan Wi-Fi Kontrol

**[English](#english)** · [ESP8266 (NodeMCU) projeleri](../README.md) · Seviye: Başlangıç

<img src="kapak.webp" alt="ESP8266 Web Sayfasından LED Yak Söndür: NodeMCU ile Telefondan Wi-Fi Kontrol" width="560">

Telefonunun tarayıcısından bir LED'i yakıp söndür. NodeMCU V3 evdeki Wi-Fi'ye bağlanır ve küçük bir web sayfası sunar; aynı ağdaki telefonda kartın IP adresini açınca büyük bir düğme görürsün. Düğmeye her dokunuşta breadboard'daki LED yanar ya da söner, sayfa da LED'in durumunu gösterir. Uygulama ya da üyelik gerekmez; IP adresi Seri Port Ekranı'na yazılır. ESP8266 yalnız **2,4 GHz** ağlara bağlanır.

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

[`03-web-sayfasindan-led-yak-sondur.ino`](03-web-sayfasindan-led-yak-sondur.ino)

Adım adım anlatım ve sorun giderme: [bluegrays.com](https://bluegrays.com/tr/projects/esp8266-web-sayfasindan-led-yak-sondur-d8540) · [Video](https://www.youtube.com/watch?v=SZilMalVtJ8)

---

## English

### ESP8266 Web Page LED Control: Turn an LED On and Off from Your Phone with a NodeMCU

Level: Beginner

Switch an LED on and off from the browser of your phone. The NodeMCU V3 joins your home Wi-Fi and serves a small web page; open the board's IP address on a phone in the same network and you get one big button. Every tap turns the LED on the breadboard on or off, and the page shows the state of the LED. No app and no account needed; the IP address is printed to the Serial Monitor. The ESP8266 only joins **2.4 GHz** networks.

| Part | Qty |
|---|---|
| NodeMCU V3 (ESP8266) | 1 |
| LED | 1 |
| Resistor (220 Ω) | 1 |
| Breadboard | 1 |
| Jumper Cable | 2 |

Code with English comments: [`en/en.ino`](en/en.ino)

Step-by-step guide and troubleshooting: [bluegrays.com](https://bluegrays.com/en/projects/esp8266-web-page-led-on-off-d8540)
