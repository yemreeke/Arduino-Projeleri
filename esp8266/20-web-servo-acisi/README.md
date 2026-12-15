# ESP8266 Web'den Servo Açısı: Telefondaki Kaydırıcıyla SG90 Servoyu Döndür

**[English](#english)** · [ESP8266 (NodeMCU) projeleri](../README.md) · Seviye: Başlangıç

<img src="kapak.webp" alt="ESP8266 Web'den Servo Açısı: Telefondaki Kaydırıcıyla SG90 Servoyu Döndür" width="560">

Telefonundaki kaydırıcıyı oynat, SG90 servo **0 ile 180 derece** arasında parmağını izlesin. NodeMCU V3 evdeki Wi-Fi'ye bağlanır ve tek kaydırıcılı bir sayfa sunar; açı ekranda derece olarak yazar. Sayfa her harekette karta küçük bir istek yollar ve yenilenmez. Kart açılınca servo ortada, 90 derecede durur. Servo gücünü 3V3'ten değil **VIN** pininden (5 V) alır. Açılar Seri Port'a da yazılır. ESP8266 yalnız 2,4 GHz ağlara bağlanır.

## Malzemeler

| Parça | Adet |
|---|---|
| NodeMCU V3 (ESP8266) | 1 |
| SG90 Servo Motor | 1 |
| Breadboard | 1 |
| Jumper Kablo | 4 |

## Devre şeması

<img src="devre.webp" alt="Devre şeması" width="800">

## Kod

[`20-web-servo-acisi.ino`](20-web-servo-acisi.ino)

Adım adım anlatım ve sorun giderme: [bluegrays.com](https://bluegrays.com/tr/projects/esp8266-web-servo-acisi-d8598) · [Video](https://www.youtube.com/watch?v=3wohWlq-UAg)

---

## English

### ESP8266 Servo Angle from the Web: Turn an SG90 Servo with a Slider on Your Phone

Level: Beginner

Move the slider on your phone and the SG90 servo follows your finger between **0 and 180 degrees**. The NodeMCU V3 joins your home Wi-Fi and serves a page with a single slider; the angle is shown in degrees. Every move sends the board a small request and the page never reloads. When the board starts, the servo rests in the middle at 90 degrees. The servo takes its power from the **VIN** pin (5 V), not from 3V3. Angles are also printed on the Serial port. The ESP8266 only joins 2.4 GHz networks.

| Part | Qty |
|---|---|
| NodeMCU V3 (ESP8266) | 1 |
| SG90 Servo Motor | 1 |
| Breadboard | 1 |
| Jumper Cable | 4 |

Code with English comments: [`en/en.ino`](en/en.ino)

Step-by-step guide and troubleshooting: [bluegrays.com](https://bluegrays.com/en/projects/esp8266-web-servo-angle-d8598)
