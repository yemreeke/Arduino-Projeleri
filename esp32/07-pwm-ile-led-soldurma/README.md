# ESP32 PWM ile LED Soldurma (Fade)

**[English](#english)** · [ESP32 projeleri](../README.md) · Seviye: Başlangıç

<img src="kapak.webp" alt="ESP32 PWM ile LED Soldurma (Fade)" width="560">

LED'in parlaklığını yumuşak şekilde 0'dan max'a, max'tan 0'a değiştirme. Arduino'daki gibi analogWrite() ile PWM kontrolü yapıyoruz: ESP32 Arduino Core 3.0+ ile aynı syntax sorunsuz çalışır. Pin tanımı + pinMode + analogWrite yeterli.

## Malzemeler

| Parça | Adet |
|---|---|
| ESP32 | 1 |
| Led | 1 |
| Direnç (330R) | 1 |
| Breadboard | 1 |
| Jumper Kablo | 3 |

## Devre şeması

<img src="devre.webp" alt="Devre şeması" width="800">

## Kod

[`07-pwm-ile-led-soldurma.ino`](07-pwm-ile-led-soldurma.ino)

Adım adım anlatım ve sorun giderme: [bluegrays.com](https://bluegrays.com/tr/projects/esp32-pwm-ile-led-soldurma) · [Video](https://www.youtube.com/watch?v=XPBDT7sHd8U)

---

## English

### ESP32 LED Fade with PWM

Level: Beginner

Smoothly changing the brightness of the LED from 0 to max, from max to 0. We control PWM with analogWrite() as in Arduino - the same syntax as ESP32 Arduino Core 3.0+ works without problems. Pin definition + pinMode + analogWrite is enough.

| Part | Qty |
|---|---|
| ESP32 | 1 |
| LED | 1 |
| Resistor (330R) | 1 |
| Breadboard | 1 |
| Jumper Cable | 3 |

Code with English comments: [`en/en.ino`](en/en.ino)

Step-by-step guide and troubleshooting: [bluegrays.com](https://bluegrays.com/en/projects/esp32-led-fade-with-pwm)
