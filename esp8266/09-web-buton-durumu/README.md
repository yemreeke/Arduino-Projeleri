# ESP8266 Web'den Buton Durumu: NodeMCU'daki Butona Bas, Telefondaki Sayfa Anında Göstersin

**[English](#english)** · [ESP8266 (NodeMCU) projeleri](../README.md) · Seviye: Başlangıç

<img src="kapak.webp" alt="ESP8266 Web'den Buton Durumu: NodeMCU'daki Butona Bas, Telefondaki Sayfa Anında Göstersin" width="560">

Breadboard'daki butona bas, telefonundaki web sayfası **BASILDI** yazsın ve basışları saysın. NodeMCU V3 evdeki Wi-Fi'ye bağlanır ve bir durum sayfası sunar. Sayfadaki küçük betik karta saniyede üç kez durumu sorar; sayfa yenilenmeden kendini günceller. Buton için direnç gerekmez: kod kartın iç direncini (**INPUT_PULLUP**) kullanır ve temas titreşimini 30 ms'lik bir süzgeçle ayıklar. ESP8266 yalnız 2,4 GHz ağlara bağlanır.

## Malzemeler

| Parça | Adet |
|---|---|
| NodeMCU V3 (ESP8266) | 1 |
| Push buton | 1 |
| Breadboard | 1 |
| Jumper Kablo | 2 |

## Devre şeması

<img src="devre.webp" alt="Devre şeması" width="800">

## Kod

[`09-web-buton-durumu.ino`](09-web-buton-durumu.ino)

Adım adım anlatım ve sorun giderme: [bluegrays.com](https://bluegrays.com/tr/projeler/esp8266-web-buton-durumu-d8564) · [Video](https://www.youtube.com/watch?v=gOp_lM67Pfk)

---

## English

### ESP8266 Button State on a Web Page: Press the Button on the NodeMCU and Your Phone Shows It at Once

Level: Beginner

Press the button on the breadboard and the web page on your phone says **PRESSED** and counts the presses. The NodeMCU V3 joins your home Wi-Fi and serves a status page. A small script on the page asks the board for the state three times a second, so the page updates itself without reloading. The button needs no resistor: the code uses the internal pull-up of the board (**INPUT_PULLUP**) and filters contact bounce with a 30 ms debounce. The ESP8266 only joins 2.4 GHz networks.

| Part | Qty |
|---|---|
| NodeMCU V3 (ESP8266) | 1 |
| Push button | 1 |
| Breadboard | 1 |
| Jumper Cable | 2 |

Code with English comments: [`en/en.ino`](en/en.ino)

Step-by-step guide and troubleshooting: [bluegrays.com](https://bluegrays.com/en/projects/esp8266-button-state-web-page-d8564)
