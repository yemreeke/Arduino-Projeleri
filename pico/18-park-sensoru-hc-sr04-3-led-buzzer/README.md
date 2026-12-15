# Raspberry Pi Pico Park Sensörü (HC-SR04 + 3 LED + Buzzer)

**[English](#english)** · [Raspberry Pi Pico projeleri](../README.md) · Seviye: Başlangıç

<img src="kapak.webp" alt="Raspberry Pi Pico Park Sensörü (HC-SR04 + 3 LED + Buzzer)" width="560">

Arabalardaki geri park sensörünü masana getir! Raspberry Pi Pico, HC-SR04 ultrasonik sensörle önündeki engele olan mesafeyi saniyede yaklaşık 16 kez ölçer. Engel yaklaştıkça yeşil, sarı ve kırmızı LED sırayla yanar, buzzer'ın bip sesi hızlanır; 10 cm'nin altında ses kesintisiz öter ve kırmızı LED yanıp söner. Ultrasonik ölçüm, PWM ile ses ve bloklamayan zamanlama tek projede.

## Malzemeler

| Parça | Adet |
|---|---|
| Raspberry Pi Pico W | 1 |
| HC-SR04 Mesafe Sensörü | 1 |
| Led | 3 |
| Direnç (220Ω) | 3 |
| Direnç (1 kΩ, 2 kΩ) | 2 |
| Buzzer | 1 |
| Breadboard | 1 |
| Jumper Kablo | 15 |

## Devre şeması

<img src="devre.webp" alt="Devre şeması" width="800">

## Kod

[`main.py`](main.py)

Adım adım anlatım ve sorun giderme: [bluegrays.com](https://bluegrays.com/tr/projects/raspberry-pi-pico-park-sensoru-hc-sr04-3-led-buzzer-d8186) · [Video](https://www.youtube.com/watch?v=eT4tu_EW1TE)

---

## English

### Raspberry Pi Pico Parking Sensor (HC-SR04 + 3 LEDs + Buzzer)

Level: Beginner

Bring your car's reverse parking sensor to your desk! The Raspberry Pi Pico uses an HC-SR04 ultrasonic sensor to measure the distance to an obstacle about 16 times a second. As it gets closer, the green, yellow and red LEDs light up in turn and the buzzer beeps faster; under 10 cm the tone turns continuous and the red LED flashes. Ultrasonic ranging, PWM sound and non-blocking timing in one project.

| Part | Qty |
|---|---|
| Raspberry Pi Pico W | 1 |
| HC-SR04 Distance Sensor | 1 |
| LED | 3 |
| Resistor (220Ω) | 3 |
| Resistor (1 kΩ, 2 kΩ) | 2 |
| Buzzer | 1 |
| Breadboard | 1 |
| Jumper Cable | 15 |

Code with English comments: [`en/main.py`](en/main.py)

Step-by-step guide and troubleshooting: [bluegrays.com](https://bluegrays.com/en/projects/raspberry-pi-pico-parking-sensor-hc-sr04-3-leds-buzzer-d8186)
