# ESP8266 Kaydırıcıyla LED Parlaklığı: NodeMCU ile Telefondan PWM Ayarı

**[English](#english)** · [ESP8266 (NodeMCU) projeleri](../README.md) · Seviye: Başlangıç

<img src="kapak.webp" alt="ESP8266 Kaydırıcıyla LED Parlaklığı: NodeMCU ile Telefondan PWM Ayarı" width="560">

Telefonunun tarayıcısındaki kaydırıcıyı oynat, LED'in parlaklığı parmağını izlesin. NodeMCU V3 evdeki Wi-Fi'ye bağlanır ve tek kaydırıcılı bir sayfa sunar: **%0** sönük, **%100** tam parlak. Kart parlaklığı **PWM** ile ayarlar: pini çok hızlı açıp kapatır, açık kalma payı büyüdükçe LED daha parlak görünür. Sayfa her harekette karta küçük bir istek yollar ve yenilenmez. ESP8266 yalnız 2,4 GHz ağlara bağlanır.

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

[`06-kaydiricili-led-parlakligi.ino`](06-kaydiricili-led-parlakligi.ino)

Adım adım anlatım ve sorun giderme: [bluegrays.com](https://bluegrays.com/tr/projects/esp8266-kaydiricili-led-parlakligi-d8554) · [Video](https://www.youtube.com/watch?v=XxVXQie-mPU)

---

## English

### ESP8266 LED Brightness with a Web Slider: PWM Dimming from Your Phone with a NodeMCU

Level: Beginner

Move a slider in your phone's browser and let the LED follow your finger. The NodeMCU V3 joins your home Wi-Fi and serves a page with a single slider: **0%** is off, **100%** is full brightness. The board sets the brightness with **PWM**: it switches the pin on and off very fast, and the longer the on share, the brighter the LED looks. Every move sends the board a small request and the page never reloads. The ESP8266 only joins 2.4 GHz networks.

| Part | Qty |
|---|---|
| NodeMCU V3 (ESP8266) | 1 |
| LED | 1 |
| Resistor (220 Ω) | 1 |
| Breadboard | 1 |
| Jumper Cable | 2 |

Code with English comments: [`en/en.ino`](en/en.ino)

Step-by-step guide and troubleshooting: [bluegrays.com](https://bluegrays.com/en/projects/esp8266-led-brightness-web-slider-d8554)
