<div align="center">

<img src="screenshots/banner-tr.jpg" alt="BlueGrays" width="100%" />

# Arduino Projects

**200 ready-to-build projects for Arduino, ESP32, ESP8266, Raspberry Pi Pico, micro:bit, mBot and Deneyap Kart: code, circuit diagrams and parts lists.**

[Türkçe](README.md) · **English**

[![Build](https://github.com/yemreeke/Arduino-Projeleri/actions/workflows/derle.yml/badge.svg)](https://github.com/yemreeke/Arduino-Projeleri/actions/workflows/derle.yml)
[![Stars](https://img.shields.io/github/stars/yemreeke/Arduino-Projeleri?logo=github)](https://github.com/yemreeke/Arduino-Projeleri/stargazers)
[![License](https://img.shields.io/github/license/yemreeke/Arduino-Projeleri)](LICENSE.md)
[![Website](https://img.shields.io/badge/web-bluegrays.com-1E6FD9)](https://bluegrays.com/en)

</div>

## Projects

<table>
<tr>
<td width="25%" valign="top"><a href="arduino/README.md"><img src="arduino/03-trafik-lambasi/kapak.webp" alt="Arduino Uno"></a><br><b><a href="arduino/README.md">Arduino Uno</a></b><br><sub>LEDs, buttons, sensors, buzzer and HC-05 Bluetooth<br>25 projects</sub></td>
<td width="25%" valign="top"><a href="esp32/README.md"><img src="esp32/21-bluetooth-araba-l298n/kapak.webp" alt="ESP32"></a><br><b><a href="esp32/README.md">ESP32</a></b><br><sub>Wi-Fi, web server, Bluetooth LE and IoT<br>25 projects</sub></td>
<td width="25%" valign="top"><a href="esp8266/README.md"><img src="esp8266/22-oled-hava-durumu-open-meteo/kapak.webp" alt="ESP8266 (NodeMCU)"></a><br><b><a href="esp8266/README.md">ESP8266 (NodeMCU)</a></b><br><sub>Wi-Fi projects you control from your phone<br>25 projects</sub></td>
<td width="25%" valign="top"><a href="pico/README.md"><img src="pico/17-led-kamp-atesi-8x8-neopixel-matris/kapak.webp" alt="Raspberry Pi Pico"></a><br><b><a href="pico/README.md">Raspberry Pi Pico</a></b><br><sub>LEDs, games and sensors in MicroPython; IoT on Pico W<br>25 projects</sub></td>
</tr>
<tr>
<td width="25%" valign="top"><a href="microbit/README.md"><img src="microbit/01-ilk-program-atan-kalp/kapak.webp" alt="BBC micro:bit"></a><br><b><a href="microbit/README.md">BBC micro:bit</a></b><br><sub>MicroPython projects that need no extra parts<br>25 projects</sub></td>
<td width="25%" valign="top"><a href="mbot/README.md"><img src="mbot/19-dans-eden-robot/kapak.webp" alt="Makeblock mBot"></a><br><b><a href="mbot/README.md">Makeblock mBot</a></b><br><sub>Robot projects with motors, line and distance sensors<br>25 projects</sub></td>
<td width="25%" valign="top"><a href="deneyap/README.md"><img src="deneyap/01-led-yakma/kapak.webp" alt="Deneyap Kart"></a><br><b><a href="deneyap/README.md">Deneyap Kart</a></b><br><sub>Turkey's ESP32-based development board<br>25 projects</sub></td>
<td width="25%" valign="top"><a href="elektronik/README.md"><img src="elektronik/10-rgb-led-ile-renk-karistirma-devresi/kapak.webp" alt="Basic Electronics"></a><br><b><a href="elektronik/README.md">Basic Electronics</a></b><br><sub>Circuits without code: resistors, transistors, 555 and logic gates<br>25 projects</sub></td>
</tr>
</table>

The 56 older Arduino projects shared between 2021 and 2024 are kept in [klasikler](arduino/klasikler/README.md) (classics).

## What is in each project?

| File | Content |
|---|---|
| `README.md` | Description, parts list and circuit diagram (Turkish and English) |
| `<project>.ino` or `main.py` | Code with Turkish comments |
| `en/` | The same code with English comments |
| `devre.webp`, `kapak.webp` | Circuit diagram and project image |

## Getting started

1. [Download the repository](https://github.com/yemreeke/Arduino-Projeleri/archive/refs/heads/main.zip) or clone it: `git clone https://github.com/yemreeke/Arduino-Projeleri.git`
2. Open the folder of your board and pick a project. New to electronics? Start with [LED Blink](arduino/01-led-yakma/README.md#english).
3. Build the circuit from the diagram.
4. Open `en/en.ino` in the Arduino IDE, install the libraries listed on the page and upload. `main.py` files are for MicroPython.

## Full list

<details>
<summary><b>Arduino Uno</b> (25)</summary>

| No | Project | Level |
|---|---|---|
| 01 | [LED Blink](arduino/01-led-yakma/README.md#english) | Beginner |
| 02 | [Two LEDs Blinking Alternately](arduino/02-2-adet-led-yakma/README.md#english) | Beginner |
| 03 | [Traffic Light](arduino/03-trafik-lambasi/README.md#english) | Beginner |
| 04 | [LED Police Lights](arduino/04-polis-cakar/README.md#english) | Beginner |
| 05 | [LED Chaser](arduino/05-yuruyen-led/README.md#english) | Intermediate |
| 06 | [Knight Rider LED Effect](arduino/06-karasimsek-led/README.md#english) | Intermediate |
| 07 | [LED Chaser with Adjustable Speed](arduino/07-hiz-ayarli-yuruyen-led/README.md#english) | Intermediate |
| 08 | [Knight Rider LED Effect with Adjustable Speed](arduino/08-hiz-ayarli-karasimsek-led/README.md#english) | Intermediate |
| 09 | [LED Control with a Push Button (Push)](arduino/09-buton-ile-led-yakma-push/README.md#english) | Beginner |
| 10 | [Toggle an LED with a Button (On/Off)](arduino/10-buton-ile-led-yakma-on-off/README.md#english) | Beginner |
| 11 | [Measuring Light Intensity with an LDR](arduino/11-ldr-ile-isik-siddeti-okuma/README.md#english) | Beginner |
| 12 | [Night Light with Ldr](arduino/12-ldr-ile-gece-lambasi/README.md#english) | Beginner |
| 13 | [Using a Buzzer](arduino/13-buzzer-kullanimi/README.md#english) | Beginner |
| 14 | [Frequency Setting with Buzzer](arduino/14-buzzer-ile-frekans-ayari/README.md#english) | Intermediate |
| 15 | [Turkish National Anthem with Buzzer](arduino/15-buzzer-ile-istiklal-marsi/README.md#english) | Intermediate |
| 16 | [Reading IR Remote Control Codes](arduino/16-ir-alici-ve-kumanda-deger-okuma/README.md#english) | Beginner |
| 17 | [Led On/Off with IR Receiver and Remote Control](arduino/17-ir-alici-ve-kumanda-ile-led-acma-kapatma/README.md#english) | Intermediate |
| 18 | [HC-SR04 Distance Measurement (Serial Display)](arduino/18-hc-sr04-mesafe-olcme-serial-ekran/README.md#english) | Beginner |
| 19 | [Reading a Reed Switch](arduino/19-reed-role-deger-okuma/README.md#english) | Beginner |
| 20 | [DS1302 RTC Clock Module Setup](arduino/20-ds1302-rtc-saat-modulu-kurulum/README.md#english) | Beginner |
| 21 | [Temperature and Humidity with DHT11](arduino/21-dht11-ile-sicaklik-ve-nem/README.md#english) | Intermediate |
| 22 | [3x4 Keypad Operation](arduino/22-3x4-keypad-kullanim/README.md#english) | Beginner |
| 23 | [Arduino Uno + HC-05 Bluetooth Car (L298N)](arduino/23-hc05-bluetooth-araba-l298n/README.md#english) | Beginner |
| 24 | [Arduino Uno + HC-05 Bluetooth LED and Relay](arduino/24-hc05-bluetooth-led-ve-role/README.md#english) | Beginner |
| 25 | [Arduino Uno + HC-05 Bluetooth Temperature and Humidity (DHT11)](arduino/25-hc05-bluetooth-sicaklik-ve-nem-dht11/README.md#english) | Beginner |

</details>

<details>
<summary><b>ESP32</b> (25)</summary>

| No | Project | Level |
|---|---|---|
| 01 | [LED Blink with ESP32](esp32/01-led-yakma/README.md#english) | Beginner |
| 02 | [ESP32 LED Control with Push Button (Push)](esp32/02-buton-ile-led-kontrol-push/README.md#english) | Beginner |
| 03 | [ESP32 LED Control with Pushbutton (Toggle)](esp32/03-buton-ile-led-kontrol-toggle/README.md#english) | Beginner |
| 04 | [ESP32 Built-in LED Blink](esp32/04-dahili-led-yakma/README.md#english) | Beginner |
| 05 | [ESP32 Traffic Light](esp32/05-trafik-lambasi/README.md#english) | Beginner |
| 06 | [ESP32 Knight Rider LED](esp32/06-yuruyen-led/README.md#english) | Beginner |
| 07 | [ESP32 LED Fade with PWM](esp32/07-pwm-ile-led-soldurma/README.md#english) | Beginner |
| 08 | [ESP32 RGB LED Control](esp32/08-rgb-led-kontrolu/README.md#english) | Beginner |
| 09 | [Reading Light Intensity with the ESP32 LDR Module](esp32/09-ldr-modulu-ile-isik-siddeti-okuma/README.md#english) | Beginner |
| 10 | [ESP32 HC-SR04 Ultrasonic Distance Sensor](esp32/10-hc-sr04-ultrasonik-mesafe-olcer/README.md#english) | Intermediate |
| 11 | [ESP32 DHT22 Temperature and Humidity (with LCD Display)](esp32/11-dht22-sicaklik-ve-nem-lcd-ekranli/README.md#english) | Intermediate |
| 12 | [ESP32 MQ-2 Gas/Smoke Detector Alarm](esp32/12-mq2-gaz-duman-dedektoru-alarmi/README.md#english) | Intermediate |
| 13 | [ESP32 RFID RC522 Card Reader (with LCD)](esp32/13-rfid-rc522-kart-okuyucu-lcd-ekranli/README.md#english) | Intermediate |
| 14 | [ESP32 Wi-Fi STA Connection (with LCD Screen)](esp32/14-wi-fi-sta-baglantisi-lcd-ekranli/README.md#english) | Advanced |
| 15 | [ESP32 Asynchronous Web Server (with IP Display on LCD)](esp32/15-async-web-server-telefon-pc-den-led-kontrolu/README.md#english) | Advanced |
| 16 | [ESP32 IoT Room Station (Relay + DHT22)](esp32/16-iot-oda-istasyonu-role-dht22/README.md#english) | Intermediate |
| 17 | [ESP32 IoT Lamp Switch (Relay)](esp32/17-iot-lamba-anahtari-role/README.md#english) | Beginner |
| 18 | [ESP32 IoT RGB LED Strip (WS2812B)](esp32/18-iot-rgb-led-serit-ws2812b/README.md#english) | Intermediate |
| 19 | [ESP32 IoT Plant Watering (Soil Sensor + Pump)](esp32/19-iot-bitki-sulama-nem-sensoru-pompa/README.md#english) | Intermediate |
| 20 | [ESP32 IoT Curtain Opener (SG90 Servo)](esp32/20-iot-perde-acici-sg90-servo/README.md#english) | Intermediate |
| 21 | [ESP32 Bluetooth Car (L298N)](esp32/21-bluetooth-araba-l298n/README.md#english) | Beginner |
| 22 | [ESP32 Bluetooth LED and Relay](esp32/22-bluetooth-led-ve-role/README.md#english) | Beginner |
| 23 | [ESP32 Bluetooth Temp and Humidity (DHT11)](esp32/23-bluetooth-sicaklik-ve-nem-dht11/README.md#english) | Beginner |
| 24 | [ESP32 Bluetooth Text on an LCD](esp32/24-bluetooth-ile-lcdye-yazi/README.md#english) | Beginner |
| 25 | [ESP32 Bluetooth Phone Piano](esp32/25-bluetooth-telefon-piyanosu/README.md#english) | Beginner |

</details>

<details>
<summary><b>ESP8266 (NodeMCU)</b> (25)</summary>

| No | Project | Level |
|---|---|---|
| 01 | [ESP8266 First Program with the Onboard LED: Slow Blink and Heartbeat on a NodeMCU](esp8266/01-kart-ustu-led-ilk-program/README.md#english) | Beginner |
| 02 | [ESP8266 Wi-Fi Network Scanner: List Nearby Networks by Signal Strength with a NodeMCU](esp8266/02-wifi-ag-tarayici/README.md#english) | Beginner |
| 03 | [ESP8266 Web Page LED Control: Turn an LED On and Off from Your Phone with a NodeMCU](esp8266/03-web-sayfasindan-led-yak-sondur/README.md#english) | Beginner |
| 04 | [ESP8266 Router-Free LED Control: the NodeMCU Opens Its Own Wi-Fi Network (Access Point)](esp8266/04-modemsiz-led-kontrolu-erisim-noktasi/README.md#english) | Beginner |
| 05 | [ESP8266 Web Traffic Light: Red, Yellow, Green and an Automatic Cycle from Your Phone with a NodeMCU](esp8266/05-web-trafik-lambasi/README.md#english) | Beginner |
| 06 | [ESP8266 LED Brightness with a Web Slider: PWM Dimming from Your Phone with a NodeMCU](esp8266/06-kaydiricili-led-parlakligi/README.md#english) | Beginner |
| 07 | [ESP8266 RGB LED Color Picker on the Web: Pick a Color on Your Phone and a NodeMCU Shows It at Once](esp8266/07-web-rgb-renk-secici/README.md#english) | Beginner |
| 08 | [ESP8266 Wi-Fi Signal Strength Bar: Find the Best Wi-Fi Spot at Home with a NodeMCU and 5 LEDs](esp8266/08-wifi-sinyal-cubugu/README.md#english) | Beginner |
| 09 | [ESP8266 Button State on a Web Page: Press the Button on the NodeMCU and Your Phone Shows It at Once](esp8266/09-web-buton-durumu/README.md#english) | Beginner |
| 10 | [ESP8266 Web Doorbell: Tap the Bell on Your Phone and the NodeMCU Plays Ding Dong](esp8266/10-web-kapi-zili/README.md#english) | Beginner |
| 11 | [ESP8266 Web Relay Switch: Tap on Your Phone and the NodeMCU Switches the Relay](esp8266/11-web-role-anahtari/README.md#english) | Beginner |
| 12 | [ESP8266 NTP Internet Clock: Let the NodeMCU Learn the Time Online, No Battery or Module](esp8266/12-ntp-internet-saati/README.md#english) | Beginner |
| 13 | [ESP8266 Easy Address: No IP to Remember, Type bluegrays.local and Switch the LED from Your Phone](esp8266/13-kolay-adres-bluegrays-local/README.md#english) | Beginner |
| 14 | [ESP8266 Web Light Meter: Measure the Room Light with an LDR and See It as a Percentage on Your Phone](esp8266/14-web-isik-olcer-ldr/README.md#english) | Beginner |
| 15 | [ESP8266 Web Potentiometer Gauge: Turn the Knob and the Needle on Your Phone Follows Live](esp8266/15-web-potansiyometre-gostergesi/README.md#english) | Beginner |
| 16 | [ESP8266 Web Soil Moisture Meter: See the Moisture of Your Plant Pot on Your Phone and Know When to Water](esp8266/16-web-toprak-nem-olcer/README.md#english) | Beginner |
| 17 | [ESP8266 Web Rain Alert: The Page on Your Phone Tells You When It Starts to Rain](esp8266/17-web-yagmur-uyarisi/README.md#english) | Beginner |
| 18 | [ESP8266 DHT11 Web Thermometer: See the Temperature and Humidity of Your Room on Your Phone](esp8266/18-dht11-web-termometresi/README.md#english) | Beginner |
| 19 | [ESP8266 Web Motion Indicator: The Page on Your Phone Turns Red When the PIR Sensor Sees Motion](esp8266/19-web-hareket-gostergesi-pir/README.md#english) | Beginner |
| 20 | [ESP8266 Servo Angle from the Web: Turn an SG90 Servo with a Slider on Your Phone](esp8266/20-web-servo-acisi/README.md#english) | Beginner |
| 21 | [ESP8266 OLED NTP Digital Clock: Time, Date and Day Name on a 0.96 Inch Screen](esp8266/21-oled-ntp-dijital-saat/README.md#english) | Intermediate |
| 22 | [ESP8266 OLED Weather Display: Your City's Weather from Open-Meteo with an Icon](esp8266/22-oled-hava-durumu-open-meteo/README.md#english) | Intermediate |
| 23 | [ESP8266 Send Messages to an LCD from Your Phone: Your Text on a 16x2 I2C Screen](esp8266/23-lcd-telefondan-mesaj/README.md#english) | Intermediate |
| 24 | [ESP8266 Waterproof Thermometer: Tea, Aquarium and Bath Water Temperature with a DS18B20 Probe on an OLED and Your Phone](esp8266/24-ds18b20-su-gecirmez-termometre/README.md#english) | Intermediate |
| 25 | [ESP8266 Pressure and Altitude Meter: Air Pressure and Height with a BMP280 on an OLED and Your Phone](esp8266/25-bmp280-basinc-rakim/README.md#english) | Intermediate |

</details>

<details>
<summary><b>Raspberry Pi Pico</b> (25)</summary>

| No | Project | Level |
|---|---|---|
| 01 | [Raspberry Pi Pico Onboard LED Blink (Pico and Pico W)](pico/01-dahili-led-yakma-gp25-onboard-led/README.md#english) | Beginner |
| 02 | [Raspberry Pi Pico: Controlling an External LED (Breadboard)](pico/02-harici-led-yakma-gp14-breadboard/README.md#english) | Beginner |
| 03 | [Raspberry Pi Pico Alternating Two LEDs (Blink-Flip Pattern)](pico/03-2-led-alternatif-yakma-gp14-gp13/README.md#english) | Beginner |
| 04 | [Raspberry Pi Pico Traffic Light Simulator (3 LEDs Sequential)](pico/04-trafik-lambasi-3-led-sirali-gp11-gp12-gp13/README.md#english) | Beginner |
| 05 | [Raspberry Pi Pico Police Strobe Light Effect (Red + Blue)](pico/05-polis-cakar-efekti-kirmizi-mavi-strobe-gp11/README.md#english) | Beginner |
| 06 | [Raspberry Pi Pico 3-Burst Police Flip-Flop (2 LEDs)](pico/06-3lu-polis-cakar-3-burst-flip-flop-2-led-gp11/README.md#english) | Beginner |
| 07 | [Raspberry Pi Pico Chasing LED (6 LEDs)](pico/07-yuruyen-led-chasing-led-6-led-gp9-gp14/README.md#english) | Beginner |
| 08 | [Raspberry Pi Pico Knight Rider LED Scanner (6 LED Back-Forth)](pico/08-karasimsek-knight-rider-6-led-git-gel-gp9-gp14/README.md#english) | Beginner |
| 09 | [Raspberry Pi Pico Button Controlled LED (Push)](pico/09-buton-ile-led-yakma-push-gp14-gp2/README.md#english) | Beginner |
| 10 | [Raspberry Pi Pico Button Toggle LED](pico/10-buton-ile-led-yakma-toggle-gp14-gp2/README.md#english) | Beginner |
| 11 | [Raspberry Pi Pico: Independent Control of 2 LEDs Using 2 Buttons](pico/11-2-buton-2-led-bagimsiz-kontrol-gp12-13-gp4-5/README.md#english) | Beginner |
| 12 | [Raspberry Pi Pico Traffic Light with 4-Mode Button Selector (State Machine)](pico/12-trafik-lambasi-4-mod-buton-secici-state/README.md#english) | Intermediate |
| 13 | [Raspberry Pi Pico Button Debounce: IRQ vs Software Polling](pico/13-buton-debounce-karsilastirma-irq-vs-software/README.md#english) | Intermediate |
| 14 | [Raspberry Pi Pico PWM LED Fade (Breathing Effect)](pico/14-pwm-ile-led-fade-nefes-efekti-gp14/README.md#english) | Beginner |
| 15 | [Raspberry Pi Pico RGB LED Color Cycle (3-Channel PWM)](pico/15-rgb-led-renk-cevrimi-3-kanal-pwm-gp11-13/README.md#english) | Beginner |
| 16 | [Raspberry Pi Pico LED Tug of War Game (NeoPixel Strip + 2 Buttons + Buzzer)](pico/16-led-halat-cekme-oyunu-neopixel-serit-2-buton/README.md#english) | Intermediate |
| 17 | [Raspberry Pi Pico LED Campfire (8x8 NeoPixel Matrix + Potentiometer + Buzzer)](pico/17-led-kamp-atesi-8x8-neopixel-matris/README.md#english) | Intermediate |
| 18 | [Raspberry Pi Pico Parking Sensor (HC-SR04 + 3 LEDs + Buzzer)](pico/18-park-sensoru-hc-sr04-3-led-buzzer/README.md#english) | Beginner |
| 19 | [Raspberry Pi Pico Button Piano (5 Buttons + Buzzer + Melody Recorder)](pico/19-buton-piyano-5-buton-buzzer-melodi-kaydi/README.md#english) | Beginner |
| 20 | [Raspberry Pi Pico Parking Barrier (SG90 Servo + 2 LEDs + Button + Buzzer)](pico/20-otopark-bariyeri-sg90-servo-2-led-buton-buzzer/README.md#english) | Beginner |
| 21 | [Raspberry Pi Pico Mini Weather Station (DHT22 + OLED Chart)](pico/21-mini-hava-istasyonu-dht22-oled-grafik/README.md#english) | Intermediate |
| 22 | [Raspberry Pi Pico Binary Clock (6 LEDs + Button)](pico/22-ikili-saat-6-led-buton/README.md#english) | Beginner |
| 23 | [Pico W IoT Temperature and Humidity (DHT22)](pico/23-pico-w-iot-sicaklik-ve-nem-dht22/README.md#english) | Beginner |
| 24 | [Pico W IoT Door Sensor (Reed Switch)](pico/24-pico-w-iot-kapi-sensoru-reed/README.md#english) | Beginner |
| 25 | [Pico W IoT Motion Counter (PIR)](pico/25-pico-w-iot-hareket-sayaci-pir/README.md#english) | Beginner |

</details>

<details>
<summary><b>BBC micro:bit</b> (25)</summary>

| No | Project | Level |
|---|---|---|
| 01 | [First Program with micro:bit: Beating Heart](microbit/01-ilk-program-atan-kalp/README.md#english) | Beginner |
| 02 | [micro:bit Name Badge: Scrolling Text on the LED Display](microbit/02-isim-rozeti-kayan-yazi/README.md#english) | Beginner |
| 03 | [micro:bit Mood Badge: Faces with Buttons A and B](microbit/03-ruh-hali-rozeti-a-b-butonlari/README.md#english) | Beginner |
| 04 | [Ticklish micro:bit: A Board That Giggles When You Touch the Logo](microbit/04-gidiklanan-kart-dokunmatik-logo/README.md#english) | Beginner |
| 05 | [micro:bit Digital Dice: Shake to Roll](microbit/05-dijital-zar-salla-ve-at/README.md#english) | Beginner |
| 06 | [micro:bit Pocket Doorbell: Ding Dong](microbit/06-cep-kapi-zili-ding-dong/README.md#english) | Beginner |
| 07 | [micro:bit Spirit Level: A Dot That Slides as You Tilt](microbit/07-su-terazisi-egimle-kayan-nokta/README.md#english) | Beginner |
| 08 | [micro:bit Clap Lamp](microbit/08-alkisla-yanan-lamba/README.md#english) | Beginner |
| 09 | [micro:bit Night Light: Sun or Moon](microbit/09-gece-lambasi-gunes-mi-ay-mi/README.md#english) | Beginner |
| 10 | [micro:bit Pocket Thermometer](microbit/10-cep-termometresi/README.md#english) | Beginner |
| 11 | [micro:bit Digital Compass: Arrow to North](microbit/11-dijital-pusula-kuzeyi-gosteren-ok/README.md#english) | Beginner |
| 12 | [micro:bit Click Counter: How Many Went By](microbit/12-tiklamali-sayac-kac-kisi-gecti/README.md#english) | Beginner |
| 13 | [micro:bit Rock Paper Scissors: Shake to Play](microbit/13-tas-kagit-makas-salla-ve-oyna/README.md#english) | Beginner |
| 14 | [micro:bit Magic Ball: Yes or No](microbit/14-sihirli-top-evet-mi-hayir-mi/README.md#english) | Beginner |
| 15 | [micro:bit Fast Finger: Reaction Timer](microbit/15-hizli-parmak-refleks-olcer/README.md#english) | Beginner |
| 16 | [micro:bit Coin Flip: The Spinning Coin](microbit/16-yazi-tura-donen-para/README.md#english) | Beginner |
| 17 | [micro:bit Countdown Rocket](microbit/17-geri-sayim-roketi/README.md#english) | Beginner |
| 18 | [micro:bit Quiet Library: Noise Meter](microbit/18-sessiz-kutuphane-gurultu-olcer/README.md#english) | Beginner |
| 19 | [micro:bit Don't Drop Me: Freefall Alarm](microbit/19-dusurme-beni-serbest-dusus-alarmi/README.md#english) | Beginner |
| 20 | [micro:bit Blow Out the Candle: A Flame the Microphone Puts Out](microbit/20-mum-ufle-mikrofonla-sonen-alev/README.md#english) | Beginner |
| 21 | [micro:bit Hourglass: Flip It and the Sand Flows](microbit/21-kum-saati-cevir-kumlar-aksin/README.md#english) | Beginner |
| 22 | [micro:bit Pocket Music Box: Built-in Tunes](microbit/22-cep-muzik-kutusu-hazir-melodiler/README.md#english) | Beginner |
| 23 | [micro:bit Firefly Jar: More Lights in the Dark](microbit/23-ates-bocegi-kavanozu/README.md#english) | Beginner |
| 24 | [micro:bit Talking Board: Numbers in a Robot Voice](microbit/24-konusan-kart-robot-sesi/README.md#english) | Beginner |
| 25 | [micro:bit Snow Globe: Shake It and Let It Snow](microbit/25-kar-kuresi-salla-kar-yagsin/README.md#english) | Beginner |

</details>

<details>
<summary><b>Makeblock mBot</b> (25)</summary>

| No | Project | Level |
|---|---|---|
| 01 | [First Program with mBot: Light Up the Onboard RGB LEDs](mbot/01-ilk-program-rgb-led/README.md#english) | Beginner |
| 02 | [Color Fade with mBot: A Rainbow on the RGB LEDs](mbot/02-renk-gecisi-gokkusagi/README.md#english) | Beginner |
| 03 | [First Melody with mBot: Play Notes on the Buzzer](mbot/03-ilk-melodi-buzzer/README.md#english) | Beginner |
| 04 | [Change Colors with the mBot Button: A New Color on Every Press](mbot/04-butonla-renk-degistir/README.md#english) | Beginner |
| 05 | [mBot Melody Picker: Press the Button, Change the Tune](mbot/05-butonla-melodi-secici/README.md#english) | Beginner |
| 06 | [mBot Drive Forward and Stop: First Move with the Motors](mbot/06-ileri-git-dur/README.md#english) | Beginner |
| 07 | [mBot First Drive: Forward, Backward, Right and Left](mbot/07-ilk-surus-ileri-geri-sag-sol/README.md#english) | Beginner |
| 08 | [mBot Square Drawing Robot: Four Sides with a Loop](mbot/08-kare-cizen-robot/README.md#english) | Beginner |
| 09 | [mBot Speed Levels: Slow, Medium, Fast](mbot/09-hiz-ayari-yavas-orta-hizli/README.md#english) | Beginner |
| 10 | [mBot Night Light: LEDs That Turn On in the Dark with the Light Sensor](mbot/10-isik-sensoru-gece-lambasi/README.md#english) | Beginner |
| 11 | [mBot Dark Alarm: A Buzzer That Sounds When the Light Goes Out](mbot/11-karanlik-alarmi/README.md#english) | Beginner |
| 12 | [mBot Distance Meter: Centimeters with the Ultrasonic Sensor](mbot/12-mesafe-olcer/README.md#english) | Beginner |
| 13 | [mBot Distance Color LED: Green, Yellow, Red by Distance](mbot/13-mesafe-renkli-led/README.md#english) | Beginner |
| 14 | [mBot Parking Sensor: Beeps That Speed Up as You Get Closer](mbot/14-park-sensoru/README.md#english) | Beginner |
| 15 | [mBot Stop at the Line: Brake When It Sees Black Tape](mbot/15-cizgide-dur/README.md#english) | Beginner |
| 16 | [mBot Remote Color Picker: One Color for Each Key](mbot/16-kumanda-renk-secme/README.md#english) | Beginner |
| 17 | [mBot Remote Piano: Press a Key, Play a Note](mbot/17-kumanda-piyanosu/README.md#english) | Beginner |
| 18 | [mBot Police Car: Siren, Flashing Lights and a Drive](mbot/18-polis-arabasi/README.md#english) | Beginner |
| 19 | [mBot Dancing Robot: Music, Light and Motion](mbot/19-dans-eden-robot/README.md#english) | Beginner |
| 20 | [mBot Timer: A Quarter Turn Every 10 Seconds](mbot/20-zamanlayici-donus/README.md#english) | Beginner |
| 21 | [mBot Burglar Alarm: Beep and Flash When Someone Comes Close](mbot/21-hirsiz-alarmi/README.md#english) | Beginner |
| 22 | [mBot Reflex Game: Press the Button When the Light Comes On](mbot/22-refleks-oyunu/README.md#english) | Beginner |
| 23 | [mBot Light Seeking Robot: Search and Drive Toward the Brightest Spot](mbot/23-isiga-giden-robot/README.md#english) | Intermediate |
| 24 | [mBot Light Avoiding Robot: The Night Owl](mbot/24-isiktan-kacan-robot/README.md#english) | Intermediate |
| 25 | [mBot Obstacle Avoiding Robot: Roam Without Hitting the Walls](mbot/25-engelden-kacan-robot/README.md#english) | Intermediate |

</details>

<details>
<summary><b>Deneyap Kart</b> (25)</summary>

| No | Project | Level |
|---|---|---|
| 01 | [Blink an LED with the Deneyap Kart: First Program with the Onboard RGB LED](deneyap/01-led-yakma/README.md#english) | Beginner |
| 02 | [Rainbow LED with the Deneyap Kart: Smooth Colour Fades and RGB Colour Mixing](deneyap/02-gokkusagi-led/README.md#english) | Beginner |
| 03 | [Press Counter with the Deneyap Kart: Onboard Button and a Colour-Changing RGB LED](deneyap/03-basis-sayaci/README.md#english) | Beginner |
| 04 | [One-Button Lamp with the Deneyap Kart: Toggle the LED with a Button and Edge Detection](deneyap/04-tek-tusla-lamba/README.md#english) | Beginner |
| 05 | [Breathing Lamp with the Deneyap Kart: an LED that Glows and Fades Slowly with PWM](deneyap/05-nefes-alan-lamba/README.md#english) | Beginner |
| 06 | [Reaction Timer with the Deneyap Kart: a Reflex Game with the Onboard Button and RGB LED](deneyap/06-tepki-suresi-olcer/README.md#english) | Beginner |
| 07 | [Electronic Dice with the Deneyap Kart: Press the Button, the LED Shows the Number](deneyap/07-elektronik-zar/README.md#english) | Beginner |
| 08 | [Touch to Light with the Deneyap Kart: LED with a Touch Pin and Aluminium Foil](deneyap/08-dokun-yansin/README.md#english) | Beginner |
| 09 | [How Hot Is the Chip? Deneyap Kart Processor Temperature as RGB LED Colour](deneyap/09-cip-kac-derece/README.md#english) | Beginner |
| 10 | [Is the Tea Ready? Deneyap Kart 15 Minute Brewing Timer with the Button and LED](deneyap/10-cay-demlendi-mi/README.md#english) | Beginner |
| 11 | [Police Light with the Deneyap Kart: Red and Blue Flashing RGB LED with Button Speed Control](deneyap/11-polis-cakari/README.md#english) | Beginner |
| 12 | [Single-LED Traffic Light with the Deneyap Kart: a Pedestrian Button and a State Machine](deneyap/12-trafik-lambasi/README.md#english) | Beginner |
| 13 | [Colour Command with the Deneyap Kart: Type a Colour in the Serial Monitor and the RGB LED Turns That Colour](deneyap/13-renk-komutu/README.md#english) | Beginner |
| 14 | [Morse Code Lamp with the Deneyap Kart: Turn a Word from the Serial Monitor into LED Flashes](deneyap/14-mors-feneri/README.md#english) | Beginner |
| 15 | [Holiday Light Show with the Deneyap Kart: Three Red and White RGB LED Effects at the Press of a Button](deneyap/15-bayram-isik-gosterisi/README.md#english) | Beginner |
| 16 | [Pomodoro Light with the Deneyap Kart: 25 Minutes of Work, 5 Minutes of Break](deneyap/16-pomodoro-isigi/README.md#english) | Beginner |
| 17 | [Secret Knock Code with the Deneyap Kart: A Rhythm Lock with Short and Long Presses](deneyap/17-gizli-vurus-sifresi/README.md#english) | Beginner |
| 18 | [Sleeping Board with the Deneyap Kart: Deep Sleep, Button Wake Up and RTC Memory](deneyap/18-uyuyan-kart/README.md#english) | Intermediate |
| 19 | [Battery Check with the Deneyap Kart: Show the Li-Po Battery Voltage with the RGB LED](deneyap/19-pil-ne-durumda/README.md#english) | Beginner |
| 20 | [Fruit Piano with the Deneyap Kart: C D E F with Touch Pins and a Passive Buzzer](deneyap/20-meyve-piyanosu/README.md#english) | Intermediate |
| 21 | [Smart Night Lamp with the Deneyap Kart: an LED That Fades On in the Dark with an LDR Module](deneyap/21-akilli-gece-lambasi/README.md#english) | Beginner |
| 22 | [Potentiometer Colour Wheel with the Deneyap Kart: Turn the Knob, Change the RGB LED Colour](deneyap/22-potansiyometre-renk-carki/README.md#english) | Beginner |
| 23 | [Room Climate Lamp with the Deneyap Kart: Temperature and Humidity with a DHT11, Blue When Cold and Red When Hot](deneyap/23-oda-iklim-lambasi/README.md#english) | Beginner |
| 24 | [Water-Me Plant Pot with the Deneyap Kart: an LED That Blinks When the Soil Dries, with a Soil Moisture Sensor and Calibration](deneyap/24-beni-sula-saksisi/README.md#english) | Intermediate |
| 25 | [Rain Alarm with the Deneyap Kart: a Bring-In-the-Laundry Warning at the First Drop with a Rain Sensor and a Buzzer](deneyap/25-yagmur-habercisi/README.md#english) | Beginner |

</details>

<details>
<summary><b>Basic Electronics</b> (25)</summary>

| No | Project | Level |
|---|---|---|
| 01 | [LED and Resistor: Your First Circuit](elektronik/01-led-ve-direnc-ile-ilk-devre-led-yakma/README.md#english) | Beginner |
| 02 | [Light an LED with a Push Button](elektronik/02-butonla-led-yakma-devresi-push-buton/README.md#english) | Beginner |
| 03 | [Series and Parallel LEDs](elektronik/03-seri-ve-paralel-led-baglantisi-devresi/README.md#english) | Beginner |
| 04 | [Dim an LED with a Potentiometer](elektronik/04-potansiyometre-ile-led-parlaklik-ayari/README.md#english) | Beginner |
| 05 | [Voltage Divider: Brightness with an LDR](elektronik/05-gerilim-bolucu-ldr-ile-parlaklik-devresi/README.md#english) | Beginner |
| 06 | [Capacitor: Slow-Fading LED](elektronik/06-kondansator-ile-yavas-sonen-led-devresi/README.md#english) | Beginner |
| 07 | [Diode: One-Way Path](elektronik/07-diyot-nedir-tek-yonlu-akim-devresi/README.md#english) | Beginner |
| 08 | [AND, OR with Buttons](elektronik/08-butonlarla-ve-veya-mantik-kapisi-devresi/README.md#english) | Beginner |
| 09 | [Two-Way Switch: One Light from Two Places](elektronik/09-vaviyen-anahtar-baglantisi-iki-yerden-led/README.md#english) | Beginner |
| 10 | [Color Mixing with an RGB LED](elektronik/10-rgb-led-ile-renk-karistirma-devresi/README.md#english) | Beginner |
| 11 | [Transistor as a Switch: Lighting an LED with a Small Current](elektronik/11-transistorlu-anahtar-kucuk-akimla-led-yakma/README.md#english) | Beginner |
| 12 | [Transistor Flip-Flop: Two-LED Flasher Circuit](elektronik/12-transistorlu-flip-flop-iki-ledli-flasor/README.md#english) | Intermediate |
| 13 | [Transistor Memory: Two-Button Flip-Flop Circuit](elektronik/13-transistorlu-bellek-iki-butonlu-flip-flop/README.md#english) | Intermediate |
| 14 | [555 Flasher: Blinking LED Circuit](elektronik/14-555-ile-flasor-yanip-sonen-led-devresi/README.md#english) | Beginner |
| 15 | [555 Timer: Press the Button, Light for 5 Seconds](elektronik/15-555-zamanlayici-butona-bas-5-saniye-yansin/README.md#english) | Beginner |
| 16 | [555 Flip-Flop: Two-Button Memory Circuit](elektronik/16-555-ile-flip-flop-iki-butonlu-hafiza-devresi/README.md#english) | Beginner |
| 17 | [Basic Gates: AND, OR and NOT Circuit](elektronik/17-temel-kapilar-and-or-ve-not-devresi/README.md#english) | Beginner |
| 18 | [Every Gate from NAND: One IC, Three Operations](elektronik/18-nand-ile-butun-kapilar-tek-entegre-uc-islem/README.md#english) | Beginner |
| 19 | [SR Latch: 1-Bit Memory with Two NOR Gates](elektronik/19-sr-tutucu-iki-nor-kapisiyla-1-bitlik-bellek/README.md#english) | Beginner |
| 20 | [D Flip-Flop: 1-Bit Memory with the 74HC74](elektronik/20-d-flip-flop-74hc74-ile-1-bitlik-bellek/README.md#english) | Beginner |
| 21 | [JK Flip-Flop: Four-Mode Memory with the CD4027](elektronik/21-jk-flip-flop-cd4027-ile-dort-modlu-bellek/README.md#english) | Intermediate |
| 22 | [T Flip-Flop: Divide-by-Two Circuit with the 74HC74](elektronik/22-t-flip-flop-74hc74-ile-ikiye-bolucu-devre/README.md#english) | Intermediate |
| 23 | [4017 Running Light: 10 LEDs Stepped by a Button](elektronik/23-4017-ile-yuruyen-isik-butonla-ilerleyen-10-led/README.md#english) | Intermediate |
| 24 | [555 and 4017 Running Light: 10 LEDs with Adjustable Speed](elektronik/24-555-ve-4017-ile-yuruyen-isik-hizi-ayarlanan-10/README.md#english) | Intermediate |
| 25 | [Adjustable Power Supply with the LM317](elektronik/25-lm317-ile-ayarli-guc-kaynagi/README.md#english) | Beginner |

</details>

## Does the code compile?

Yes. On every change GitHub Actions compiles all `.ino` files for their own board and checks the syntax of the `.py` files. To run it yourself:

```bash
sh scripts/kutuphaneler.sh          # libraries (needs arduino-cli)
python3 scripts/derle.py arduino    # compile one folder
```

## Contributing

Found a bug, or a sketch did not work for you? [Open an issue](https://github.com/yemreeke/Arduino-Projeleri/issues/new/choose). To send a fix, see [CONTRIBUTING.md](CONTRIBUTING.md).

## BlueGrays

This repository is the open-source project archive of [BlueGrays](https://bluegrays.com/en). The app and website have more than 750 projects, step-by-step builds, simulation videos and electronics tools.

[<img height="48" src="app-store.png" alt="Download on the App Store">](https://apps.apple.com/app/arduino-projects-bluegrays/id6502332602)
[<img height="48" src="google-play.png" alt="Get it on Google Play">](https://play.google.com/store/apps/details?id=com.bluegrays.ino)

- **[BlueGraysIoT](https://github.com/yemreeke/BlueGraysIoT):** our open-source Arduino library for controlling ESP32, ESP8266 and Pico W boards from your phone (MIT)
- **[Electronics tools](https://bluegrays.com/en/tools):** resistor color code, LED resistor, 555, voltage divider
- **[Blog](https://bluegrays.com/en/blog)** · **[YouTube](https://www.youtube.com/playlist?list=PL-k0V4q-STNq9xRPwyVdV3su5cynRb_XB)**

## License

[GPL-3.0](LICENSE.md)
