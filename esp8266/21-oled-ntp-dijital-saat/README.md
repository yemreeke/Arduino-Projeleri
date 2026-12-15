# ESP8266 OLED NTP Dijital Saat: Saat, Tarih ve Gün Adı 0,96 İnç Ekranda

**[English](#english)** · [ESP8266 (NodeMCU) projeleri](../README.md) · Seviye: Orta

<img src="kapak.webp" alt="ESP8266 OLED NTP Dijital Saat: Saat, Tarih ve Gün Adı 0,96 İnç Ekranda" width="560">

NodeMCU V3 evdeki Wi-Fi'ye bağlanır, saati internetteki bir **NTP** sunucusundan öğrenir ve 0,96 inç **OLED** ekranda gösterir: ortada büyük saat ve dakika, yanında saniye, üstte gün adı ve tarih, altta her dakika dolan bir saniye çubuğu. Ekran dört kabloyla **I2C** hattına bağlanır. Saat gelene kadar ekranda neyin beklendiği yazar: önce Wi-Fi, sonra NTP. Pil ya da saat modülü gerekmez; kodda Türkiye'nin saat dilimi (**UTC+3**) hazır gelir. ESP8266 yalnız 2,4 GHz ağlara bağlanır.

## Malzemeler

| Parça | Adet |
|---|---|
| NodeMCU V3 (ESP8266) | 1 |
| 0.96 inç I2C OLED Ekran | 1 |
| Breadboard | 1 |
| Jumper Kablo | 4 |

## Devre şeması

<img src="devre.webp" alt="Devre şeması" width="800">

## Kod

[`21-oled-ntp-dijital-saat.ino`](21-oled-ntp-dijital-saat.ino) · Kütüphaneler: Adafruit GFX Library, Adafruit SSD1306

Adım adım anlatım ve sorun giderme: [bluegrays.com](https://bluegrays.com/tr/projeler/esp8266-oled-ntp-dijital-saat-d8606) · [Video](https://www.youtube.com/watch?v=VDcQ5ekRnyI)

---

## English

### ESP8266 OLED NTP Digital Clock: Time, Date and Day Name on a 0.96 Inch Screen

Level: Intermediate

The NodeMCU V3 joins your home Wi-Fi, learns the time from an **NTP** server on the internet and shows it on a 0.96 inch **OLED** screen: big hours and minutes in the middle, the seconds beside them, the day name and the date on top and a seconds bar that fills up every minute. Four wires join the screen to the **I2C** bus. Until the time arrives the screen shows what the board waits for: first Wi-Fi, then NTP. No battery is needed. The ESP8266 only joins 2.4 GHz networks.

| Part | Qty |
|---|---|
| NodeMCU V3 (ESP8266) | 1 |
| 0.96 inch I2C OLED Display | 1 |
| Breadboard | 1 |
| Jumper Cable | 4 |

Code with English comments: [`en/en.ino`](en/en.ino) · Libraries: Adafruit GFX Library, Adafruit SSD1306

Step-by-step guide and troubleshooting: [bluegrays.com](https://bluegrays.com/en/projects/esp8266-oled-ntp-digital-clock-d8606)
