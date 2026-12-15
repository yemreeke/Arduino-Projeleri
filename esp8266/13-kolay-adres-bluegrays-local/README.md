# ESP8266 Kolay Adres: IP Ezberleme, Tarayıcıya bluegrays.local Yaz, LED'i Telefondan Yak

**[English](#english)** · [ESP8266 (NodeMCU) projeleri](../README.md) · Seviye: Başlangıç

<img src="kapak.webp" alt="ESP8266 Kolay Adres: IP Ezberleme, Tarayıcıya bluegrays.local Yaz, LED'i Telefondan Yak" width="560">

Tarayıcıya **bluegrays.local** yaz, NodeMCU'nun sayfası açılsın: IP adresini ezberlemek ya da her seferinde Seri Port Ekranı'na bakmak gerekmez. Kart evdeki Wi-Fi'ye bağlanır ve **mDNS** ile kendine ağda bir ad verir; aynı ağdaki telefon bu adı sorunca kart cevap verir. Sayfadaki tek düğme LED'i yakıp söndürür. Adı kodda tek satırla değiştirirsin. Uygulama ya da üyelik gerekmez. ESP8266 yalnız 2,4 GHz ağlara bağlanır.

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

[`13-kolay-adres-bluegrays-local.ino`](13-kolay-adres-bluegrays-local.ino)

Adım adım anlatım ve sorun giderme: [bluegrays.com](https://bluegrays.com/tr/projects/esp8266-kolay-adres-bluegrays-local-d8591) · [Video](https://www.youtube.com/watch?v=CKcuRyoVx-4)

---

## English

### ESP8266 Easy Address: No IP to Remember, Type bluegrays.local and Switch the LED from Your Phone

Level: Beginner

Type **bluegrays.local** in the browser and the page of the NodeMCU opens: no IP address to remember and no need to look at the Serial Monitor every time. The board joins your home Wi-Fi and gives itself a name on the network with **mDNS**; when a phone on the same network asks for that name, the board answers. The single button on the page switches the LED on and off. You change the name in one line of code. No app or account needed. The ESP8266 only joins 2.4 GHz networks.

| Part | Qty |
|---|---|
| NodeMCU V3 (ESP8266) | 1 |
| LED | 1 |
| Resistor (220 Ω) | 1 |
| Breadboard | 1 |
| Jumper Cable | 2 |

Code with English comments: [`en/en.ino`](en/en.ino)

Step-by-step guide and troubleshooting: [bluegrays.com](https://bluegrays.com/en/projects/esp8266-easy-address-bluegrays-local-d8591)
