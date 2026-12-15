# ESP8266 Web Trafik Lambası: NodeMCU ile Telefondan Kırmızı, Sarı, Yeşil ve Otomatik Döngü

**[English](#english)** · [ESP8266 (NodeMCU) projeleri](../README.md) · Seviye: Başlangıç

<img src="kapak.webp" alt="ESP8266 Web Trafik Lambası: NodeMCU ile Telefondan Kırmızı, Sarı, Yeşil ve Otomatik Döngü" width="560">

Telefonunun tarayıcısından üç renkli bir trafik lambasını yönet. NodeMCU V3 evdeki Wi-Fi'ye bağlanır ve sayfasında üç yuvarlak lamba gösterir: birine dokununca **kırmızı**, **sarı** ya da **yeşil** LED yanar ya da söner. **OTOMATİK** düğmesi gerçek bir trafik lambası gibi döngüyü başlatır: kırmızı 3 sn, yeşil 3 sn, sarı 1,5 sn. Döngü sürerken sayfa saniyede bir yenilenir ve kart dokunuşlara cevap vermeye devam eder. ESP8266 yalnız 2,4 GHz ağlara bağlanır.

## Malzemeler

| Parça | Adet |
|---|---|
| NodeMCU V3 (ESP8266) | 1 |
| Led | 3 |
| Direnç (220 Ω) | 3 |
| Breadboard | 1 |
| Jumper Kablo | 4 |

## Devre şeması

<img src="devre.webp" alt="Devre şeması" width="800">

## Kod

[`05-web-trafik-lambasi.ino`](05-web-trafik-lambasi.ino)

Adım adım anlatım ve sorun giderme: [bluegrays.com](https://bluegrays.com/tr/projeler/esp8266-web-trafik-lambasi-d8544) · [Video](https://www.youtube.com/watch?v=bIQ3SnHA-Uk)

---

## English

### ESP8266 Web Traffic Light: Red, Yellow, Green and an Automatic Cycle from Your Phone with a NodeMCU

Level: Beginner

Run a three-color traffic light from your phone's browser. The NodeMCU V3 joins your home Wi-Fi and its page shows three round lamps: tap one and the **red**, **yellow** or **green** LED turns on or off. The **AUTO** button starts the cycle of a real traffic light: red for 3 s, green for 3 s, yellow for 1.5 s. During the cycle the page reloads every second and the board keeps answering your taps. The ESP8266 only joins 2.4 GHz networks.

| Part | Qty |
|---|---|
| NodeMCU V3 (ESP8266) | 1 |
| LED | 3 |
| Resistor (220 Ω) | 3 |
| Breadboard | 1 |
| Jumper Cable | 4 |

Code with English comments: [`en/en.ino`](en/en.ino)

Step-by-step guide and troubleshooting: [bluegrays.com](https://bluegrays.com/en/projects/esp8266-web-traffic-light-d8544)
