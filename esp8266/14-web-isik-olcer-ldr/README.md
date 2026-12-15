# ESP8266 Web Işık Ölçer: LDR ile Odanın Işığını Ölç, Telefonda Yüzde Olarak Gör

**[English](#english)** · [ESP8266 (NodeMCU) projeleri](../README.md) · Seviye: Başlangıç

<img src="kapak.webp" alt="ESP8266 Web Işık Ölçer: LDR ile Odanın Işığını Ölç, Telefonda Yüzde Olarak Gör" width="560">

Elinle LDR'yi kapat, telefondaki sayı düşsün; ışık tut, yükselsin. NodeMCU V3 evdeki Wi-Fi'ye bağlanır, odanın ışığını bir **LDR** ile ölçer ve sayfada **yüzde** olarak gösterir. Sayfa yenilenmez: küçük bir betik değeri karttan saniyede iki kez sorar, sayıyı ve çubuğu günceller. Devrede yalnız bir LDR ve bir 10 kΩ direnç var; ikisi kartın tek analog girişi **A0**'a bağlanır. Uygulama ya da üyelik gerekmez. ESP8266 yalnız 2,4 GHz ağlara bağlanır.

## Malzemeler

| Parça | Adet |
|---|---|
| NodeMCU V3 (ESP8266) | 1 |
| LDR | 1 |
| Direnç (10 kΩ) | 1 |
| Breadboard | 1 |
| Jumper Kablo | 3 |

## Devre şeması

<img src="devre.webp" alt="Devre şeması" width="800">

## Kod

[`14-web-isik-olcer-ldr.ino`](14-web-isik-olcer-ldr.ino)

Adım adım anlatım ve sorun giderme: [bluegrays.com](https://bluegrays.com/tr/projeler/esp8266-web-isik-olcer-ldr-d8592) · [Video](https://www.youtube.com/watch?v=ECvi-TBwiMY)

---

## English

### ESP8266 Web Light Meter: Measure the Room Light with an LDR and See It as a Percentage on Your Phone

Level: Beginner

Cover the LDR with your hand and the number on your phone drops; shine a light on it and it rises. The NodeMCU V3 joins your home Wi-Fi, measures the room light with an **LDR** and shows it on a page as a **percentage**. The page never reloads: a small script asks the board for the value twice a second and updates the number and the bar. The circuit is just an LDR and a 10 kΩ resistor on **A0**, the only analog input of the board. No app needed. The ESP8266 only joins 2.4 GHz networks.

| Part | Qty |
|---|---|
| NodeMCU V3 (ESP8266) | 1 |
| LDR | 1 |
| Resistor (10 kΩ) | 1 |
| Breadboard | 1 |
| Jumper Cable | 3 |

Code with English comments: [`en/en.ino`](en/en.ino)

Step-by-step guide and troubleshooting: [bluegrays.com](https://bluegrays.com/en/projects/esp8266-web-light-meter-ldr-d8592)
