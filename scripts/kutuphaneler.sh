#!/bin/sh
# Derleme için gereken kütüphaneleri kurar / installs the libraries needed to compile
set -e
arduino-cli config set library.enable_unsafe_install true
arduino-cli lib update-index
arduino-cli lib install "DHT sensor library" "Adafruit Unified Sensor" IRremote Keypad "LiquidCrystal I2C" LiquidCrystal \
  Servo "Adafruit NeoPixel" "Async TCP" "ESP Async WebServer" ESP32Servo MFRC522 "Adafruit BMP280 Library" \
  "Adafruit GFX Library" "Adafruit SSD1306" ArduinoJson DallasTemperature OneWire WebSockets FastLED SevSeg Keyboard
arduino-cli lib install --git-url https://github.com/yemreeke/BlueGraysIoT.git \
  https://github.com/Makeblock-official/Makeblock-Libraries.git https://github.com/chrisfryer78/ArduinoRTClibrary.git https://github.com/song940/RFID-RC522.git
