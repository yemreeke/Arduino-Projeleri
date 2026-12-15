# ESP8266 NTP İnternet Saati: NodeMCU Saati İnternetten Öğrensin, Pil ve Modül Olmadan

**[English](#english)** · [ESP8266 (NodeMCU) projeleri](../README.md) · Seviye: Başlangıç

<img src="kapak.webp" alt="ESP8266 NTP İnternet Saati: NodeMCU Saati İnternetten Öğrensin, Pil ve Modül Olmadan" width="560">

NodeMCU V3 evdeki Wi-Fi'ye bağlanır, saati internetteki bir **NTP** sunucusundan öğrenir ve saniyede bir Seri Port'a yazar: **14:05:09**. Pil, saat modülü ya da başka bir parça gerekmez; yalnız kart ve USB kablosu yeter. Kart saati bir kez öğrenince kendi içinde saymaya devam eder ve arada bir sunucudan düzeltir. Kodda Türkiye'nin saat dilimi (**UTC+3**) hazır gelir; tek bir sayıyı değiştirerek başka bir ülkeye ayarlarsın. ESP8266 yalnız 2,4 GHz ağlara bağlanır.

## Malzemeler

| Parça | Adet |
|---|---|
| NodeMCU V3 (ESP8266) | 1 |

## Devre şeması

<img src="devre.webp" alt="Devre şeması" width="800">

## Kod

[`12-ntp-internet-saati.ino`](12-ntp-internet-saati.ino)

Adım adım anlatım ve sorun giderme: [bluegrays.com](https://bluegrays.com/tr/projects/esp8266-ntp-internet-saati-d8590) · [Video](https://www.youtube.com/watch?v=VYZkvkSMcHo)

---

## English

### ESP8266 NTP Internet Clock: Let the NodeMCU Learn the Time Online, No Battery or Module

Level: Beginner

The NodeMCU V3 joins your home Wi-Fi, learns the time from an **NTP** server on the internet and prints it to the Serial port once a second: **14:05:09**. No battery, clock module or any other part is needed; the board and a USB cable are enough. Once the board knows the time it keeps counting by itself and corrects it from the server now and then. The code comes set to the time zone of Türkiye (**UTC+3**); you change one number for another country. The ESP8266 only joins 2.4 GHz networks.

| Part | Qty |
|---|---|
| NodeMCU V3 (ESP8266) | 1 |

Code with English comments: [`en/en.ino`](en/en.ino)

Step-by-step guide and troubleshooting: [bluegrays.com](https://bluegrays.com/en/projects/esp8266-ntp-internet-clock-d8590)
