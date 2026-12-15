# ESP8266 Web'den RGB LED Renk Seçici: NodeMCU ile Telefondan Seçtiğin Renk Anında Yansın

**[English](#english)** · [ESP8266 (NodeMCU) projeleri](../README.md) · Seviye: Başlangıç

<img src="kapak.webp" alt="ESP8266 Web'den RGB LED Renk Seçici: NodeMCU ile Telefondan Seçtiğin Renk Anında Yansın" width="560">

Telefonunun tarayıcısındaki renk seçiciden bir renk seç, RGB LED o renkte yansın. NodeMCU V3 evdeki Wi-Fi'ye bağlanır ve renk seçicili bir sayfa sunar. Her renk **kırmızı**, **yeşil** ve **mavinin** karışımıdır; kart üç pinin parlaklığını **PWM** ile ayarlar. Sayfa her yeni renkte karta küçük bir istek yollar ve yenilenmez. Kod ortak katotlu LED içindir; ortak anot için tek satır değişir. ESP8266 yalnız 2,4 GHz ağlara bağlanır.

## Malzemeler

| Parça | Adet |
|---|---|
| NodeMCU V3 (ESP8266) | 1 |
| RGB Led | 1 |
| Direnç (220 Ω) | 3 |
| Breadboard | 1 |
| Jumper Kablo | 4 |

## Devre şeması

<img src="devre.webp" alt="Devre şeması" width="800">

## Kod

[`07-web-rgb-renk-secici.ino`](07-web-rgb-renk-secici.ino)

Adım adım anlatım ve sorun giderme: [bluegrays.com](https://bluegrays.com/tr/projeler/esp8266-web-rgb-renk-secici-d8555) · [Video](https://www.youtube.com/watch?v=MWgxs5e-2Dw)

---

## English

### ESP8266 RGB LED Color Picker on the Web: Pick a Color on Your Phone and a NodeMCU Shows It at Once

Level: Beginner

Pick a color in your phone's browser and the RGB LED shows it. The NodeMCU V3 joins your home Wi-Fi and serves a page with a color picker. Every color is a mix of **red**, **green** and **blue**; the board sets the brightness of three pins with **PWM**. Every new color sends the board a small request and the page never reloads. The code is written for a common cathode LED; a common anode one needs a single line changed. The ESP8266 only joins 2.4 GHz networks.

| Part | Qty |
|---|---|
| NodeMCU V3 (ESP8266) | 1 |
| RGB Led | 1 |
| Resistor (220 Ω) | 3 |
| Breadboard | 1 |
| Jumper Cable | 4 |

Code with English comments: [`en/en.ino`](en/en.ino)

Step-by-step guide and troubleshooting: [bluegrays.com](https://bluegrays.com/en/projects/esp8266-rgb-led-color-picker-web-d8555)
