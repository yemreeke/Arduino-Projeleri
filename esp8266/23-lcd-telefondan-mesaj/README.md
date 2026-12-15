# ESP8266 LCD'ye Telefondan Mesaj: Yazdığın Metin 16x2 I2C Ekranda Belirsin

**[English](#english)** · [ESP8266 (NodeMCU) projeleri](../README.md) · Seviye: Orta

<img src="kapak.webp" alt="ESP8266 LCD'ye Telefondan Mesaj: Yazdığın Metin 16x2 I2C Ekranda Belirsin" width="560">

NodeMCU V3 evdeki Wi-Fi'ye bağlanır ve tek kutulu bir web sayfası sunar. Telefonda kartın adresini aç, kutuya en fazla **32 karakter** yaz ve gönder: mesaj **16x2 I2C LCD** ekranda iki satıra bölünerek anında belirir. Kart bağlanınca LCD kendi IP adresini gösterir, adresi Seri Port'ta aramana gerek kalmaz. LCD yalnız düz Latin harflerini bilir; Türkçe harfler soru işaretine dönüşür. ESP8266 yalnız 2,4 GHz ağlara bağlanır.

## Malzemeler

| Parça | Adet |
|---|---|
| NodeMCU V3 (ESP8266) | 1 |
| I2C 2x16 LCD Ekran | 1 |
| Breadboard | 1 |
| Jumper Kablo | 5 |

## Devre şeması

<img src="devre.webp" alt="Devre şeması" width="800">

## Kod

[`23-lcd-telefondan-mesaj.ino`](23-lcd-telefondan-mesaj.ino) · Kütüphaneler: LiquidCrystal I2C

Adım adım anlatım ve sorun giderme: [bluegrays.com](https://bluegrays.com/tr/projeler/esp8266-lcd-telefondan-mesaj-d8619) · [Video](https://www.youtube.com/watch?v=ZF-l4QcLeQE)

---

## English

### ESP8266 Send Messages to an LCD from Your Phone: Your Text on a 16x2 I2C Screen

Level: Intermediate

The NodeMCU V3 joins your home Wi-Fi and serves a web page with a single text box. Open the board's address on your phone, type up to **32 characters** and send: the message shows up at once on a **16x2 I2C LCD**, split into two lines. Once connected, the LCD shows its own IP address, so you do not have to look for it in the Serial Monitor. The LCD only knows plain Latin letters; accented letters turn into question marks. The ESP8266 only joins 2.4 GHz networks.

| Part | Qty |
|---|---|
| NodeMCU V3 (ESP8266) | 1 |
| I2C 2x16 LCD Display | 1 |
| Breadboard | 1 |
| Jumper Cable | 5 |

Code with English comments: [`en/en.ino`](en/en.ino) · Libraries: LiquidCrystal I2C

Step-by-step guide and troubleshooting: [bluegrays.com](https://bluegrays.com/en/projects/esp8266-send-messages-to-an-lcd-from-your-phone-d8619)
