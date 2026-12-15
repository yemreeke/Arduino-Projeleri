# Raspberry Pi Pico LED Halat Çekme Oyunu (NeoPixel Şerit + 2 Buton + Buzzer)

**[English](#english)** · [Raspberry Pi Pico projeleri](../README.md) · Seviye: Orta

<img src="kapak.webp" alt="Raspberry Pi Pico LED Halat Çekme Oyunu (NeoPixel Şerit + 2 Buton + Buzzer)" width="560">

İki kişilik bir buton düellosu! Raspberry Pi Pico, 30 LED'lik WS2812B NeoPixel şeridi bir halata çevirir: solu kırmızı oyuncunun, sağı mavi oyuncunun. Butonuna her basışta kendi rengin bir LED ilerler; şeridi tamamen kendi rengine boyayan turu, 3 turu ilk alan maçı kazanır. Geri sayımda erken basan geri itilir, pasif buzzer her oyuncuya farklı tık sesi çalar ve maç gökkuşağıyla biter. MicroPython ile neopixel, debounce ve bloklamayan ses tek projede.

## Malzemeler

| Parça | Adet |
|---|---|
| Raspberry Pi Pico W | 1 |
| WS2812B Neopixel LED | 30 |
| Push buton | 2 |
| Buzzer | 1 |
| Breadboard | 1 |
| Jumper Kablo | 9 |

## Devre şeması

<img src="devre.webp" alt="Devre şeması" width="800">

## Kod

[`main.py`](main.py)

Adım adım anlatım ve sorun giderme: [bluegrays.com](https://bluegrays.com/tr/projects/raspberry-pi-pico-led-halat-cekme-oyunu-neopixel-serit-2-buton-buzzer-d8183) · [Video](https://www.youtube.com/watch?v=3ADy-fZSo7k)

---

## English

### Raspberry Pi Pico LED Tug of War Game (NeoPixel Strip + 2 Buttons + Buzzer)

Level: Intermediate

A two-player button duel! The Raspberry Pi Pico turns a 30-LED WS2812B NeoPixel strip into a rope: red player on the left, blue player on the right. Every press pushes your color one LED forward; fill the whole strip to win the round, and take 3 rounds to win the match. Press too early in the countdown and you lose ground, the passive buzzer gives each player a different click, and the match ends in a rainbow. neopixel, debouncing and non-blocking sound in MicroPython.

| Part | Qty |
|---|---|
| Raspberry Pi Pico W | 1 |
| WS2812B Neopixel LED | 30 |
| Push button | 2 |
| Buzzer | 1 |
| Breadboard | 1 |
| Jumper Cable | 9 |

Code with English comments: [`en/main.py`](en/main.py)

Step-by-step guide and troubleshooting: [bluegrays.com](https://bluegrays.com/en/projects/raspberry-pi-pico-led-tug-of-war-game-neopixel-strip-2-buttons-buzzer-d8183)
