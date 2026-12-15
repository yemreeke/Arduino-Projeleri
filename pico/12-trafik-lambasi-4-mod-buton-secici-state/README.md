# Raspberry Pi Pico Trafik Lambası 4 Mod Buton Seçici (State Machine)

**[English](#english)** · [Raspberry Pi Pico projeleri](../README.md) · Seviye: Orta

<img src="kapak.webp" alt="Raspberry Pi Pico Trafik Lambası 4 Mod Buton Seçici (State Machine)" width="560">

1 butonla trafik lambasının 4 farklı modu! Butona her basışta mod değişir: Normal döngü (kırmızı → sarı → yeşil), Sadece Kırmızı (dur), Sarı Flaş (dikkat/gece modu) ve Kapalı (bakım). Bu projede durum makinesini (hangi davranışın çalışacağını mode değişkeni belirler) ve (mode + 1) % 4 ile modlar arasında dönmeyi öğrenirsin.

## Malzemeler

| Parça | Adet |
|---|---|
| Raspberry Pi Pico W | 1 |
| Led | 3 |
| Direnç (220Ω) | 3 |
| Push buton | 1 |
| Breadboard | 1 |
| Jumper Kablo | 8 |

## Devre şeması

<img src="devre.webp" alt="Devre şeması" width="800">

## Kod

[`main.py`](main.py)

Adım adım anlatım ve sorun giderme: [bluegrays.com](https://bluegrays.com/tr/projeler/raspberry-pi-pico-trafik-lambasi-4-mod-buton-secici-state-machine-gp11-13-gp4-d8173) · [Video](https://www.youtube.com/watch?v=nTYu5zJcsUU)

---

## English

### Raspberry Pi Pico Traffic Light with 4-Mode Button Selector (State Machine)

Level: Intermediate

4 traffic light modes with 1 button! Each press switches the mode: Normal cycle (red → yellow → green), Red Only (stop), Flashing Yellow (caution/night mode) and Off (maintenance). You'll learn the state machine (the mode variable decides which behavior runs) and cycling through the modes with (mode + 1) % 4.

| Part | Qty |
|---|---|
| Raspberry Pi Pico W | 1 |
| LED | 3 |
| Resistor (220Ω) | 3 |
| Push button | 1 |
| Breadboard | 1 |
| Jumper Cable | 8 |

Code with English comments: [`en/main.py`](en/main.py)

Step-by-step guide and troubleshooting: [bluegrays.com](https://bluegrays.com/en/projects/raspberry-pi-pico-traffic-light-4-mode-button-selector-state-machine-gp11-13-gp4-d8173)
