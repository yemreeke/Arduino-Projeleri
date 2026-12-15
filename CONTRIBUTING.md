# Katkı · Contributing

**Türkçe** · [English](#english)

Katkılar memnuniyetle karşılanır: hata düzeltmesi, yazım düzeltmesi, çeviri ya da yeni bir devre fikri.

## Hata bildirmek
[Issue aç](https://github.com/yemreeke/Arduino-Projeleri/issues/new/choose) ve şunları yaz: proje klasörü, kartın, kütüphane sürümü, beklediğin ve gördüğün sonuç. Derleme hatasında çıktının tamamını yapıştır.

## Düzeltme göndermek
1. Depoyu fork'la ve bir dal aç.
2. Değişikliği yap. Kodun Türkçe (`<proje>.ino`) ve İngilizce (`en/en.ino`) hâlini birlikte güncelle; ikisi yalnız yorum ve metinlerde ayrılır.
3. `python3 scripts/derle.py <klasör>` ile derle. Mümkünse gerçek kartta da dene ve bunu PR'da yaz.
4. Pull request aç. Derleme testi kendiliğinden çalışır.

## Kurallar
- Pinler, devre şeması ve malzeme listesi kodla aynı olmalı.
- LED'lerde direnç kullan; 220 V ile çalışan yeni proje kabul edilmez.
- Wi-Fi şifresi ya da anahtar ekleme, `YOUR_WIFI_NAME` gibi yer tutucu kullan.
- Arduino klasöründe klasör adı ile `.ino` adı aynı olmalı.

---

## English

Contributions are welcome: bug fixes, wording, translations or a new circuit idea.

**Reporting a bug:** [open an issue](https://github.com/yemreeke/Arduino-Projeleri/issues/new/choose) with the project folder, your board, library versions, and what you expected and saw. For compile errors, paste the full output.

**Sending a fix:** fork, create a branch, and update both the Turkish sketch (`<project>.ino`) and the English one (`en/en.ino`); they differ only in comments and strings. Run `python3 scripts/derle.py <folder>`, test on a real board if you can, then open a pull request.

**Rules:** pins, diagram and parts list must match the code; LEDs need a resistor; no new 220 V projects; never commit Wi-Fi passwords or keys; the `.ino` name must match its folder.
