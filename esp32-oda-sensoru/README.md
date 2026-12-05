# 🌡️ ESP32 Oda Sensörü: Sıcaklık ve nemi telefondan gör

ESP32, DHT11 sensöründen sıcaklık ve nemi okuyup küçük bir web sayfasında yayınlar. Telefonundan tarayıcıya ESP32'nin IP adresini yazınca değerleri canlı görürsün, sayfa her 2 saniyede güncellenir. Uygulama kurmana gerek yok.

<p align="center">
  <img src="docs/telefon_ekrani.png" width="260" alt="Telefonda görünen ekran">
</p>

> Instagram'daki videodan geldiysen hoş geldin 👋 Daha fazla proje için: **[@esp5.3](https://www.instagram.com/esp5.3/)**

---

## 🧰 Malzemeler

| # | Parça | Not |
|---|---|---|
| 1 | ESP32 DevKit (30 veya 38 pin) | Wi-Fi'li mikrodenetleyici |
| 2 | DHT11 sensör modülü (3 pinli) | Daha hassas ölçüm için DHT22 de olur (koddaki tek satırı değiştirmen yeterli) |
| 3 | 3 adet dişi-dişi jumper kablo | |
| 4 | USB kablo (Micro USB / USB-C) | **Veri taşıyan** kablo olmalı, sadece şarj kablosu işe yaramaz |

## 🔌 Bağlantı

| DHT11 | ESP32 |
|---|---|
| VCC (+) | 3V3 |
| GND (−) | GND |
| DATA (OUT / S) | GPIO 4 (D4) |

<p align="center">
  <img src="docs/baglanti_semasi.png" width="420" alt="ESP32 + DHT11 bağlantı şeması">
</p>

> ⚠️ Modüllerde pin sırası farklı olabilir, **kartın üstündeki yazılara bak.**
> Çıplak 4 bacaklı DHT11 kullanıyorsan DATA ile VCC arasına 10 kΩ direnç ekle. 3 pinli modüllerde bu direnç zaten var.

## 💻 Kurulum

1. **Arduino IDE**'yi aç ve ESP32 kart paketini kur:
   *Araçlar → Kart → Kart Yöneticisi* → "**esp32**" (Espressif Systems) → Kur
2. Kütüphaneyi kur:
   *Taslak → Kütüphane Ekle → Kütüphaneleri Yönet* → "**DHT sensor library**" (Adafruit) → Kur
   Sorarsa "**Adafruit Unified Sensor**"ü de kur.
3. `ESP32_Sicaklik_Nem_Web/ESP32_Sicaklik_Nem_Web.ino` dosyasını aç ve Wi-Fi bilgilerini yaz:
   ```cpp
   const char* WIFI_ADI   = "WIFI_ADINI_YAZ";
   const char* WIFI_SIFRE = "WIFI_SIFRENI_YAZ";
   ```
4. Kart olarak **ESP32 Dev Module**'ü seç, doğru portu seç ve **Yükle**'ye bas.
5. **Seri Monitör**'ü aç ve hızı **115200 baud** yap. Şuna benzer bir satır göreceksin:
   ```
   Baglandi! Telefonundan su adrese gir: http://192.168.1.42
   ```
6. Bu adresi telefonunun tarayıcısına yaz. Telefon ile ESP32 **aynı Wi-Fi ağında** olmalı.
   iPhone'da ya da bilgisayarda `http://odam.local` adresi de çalışır.

Test etmek için sensöre nefes ver, nemin yükseldiğini göreceksin 😄

## 🛠️ Sorun giderme

| Sorun | Çözüm |
|---|---|
| Değerler `--` görünüyor / Seri Monitör'de "Sensor okunamadi" yazıyor | DATA kablosu GPIO 4'e mi takılı, VCC ile GND yer değiştirmiş mi kontrol et |
| Wi-Fi'ye bağlanmıyor, sürekli nokta basıyor | ESP32 sadece **2.4 GHz** ağlara bağlanabilir. Ağ adını ve şifreyi kontrol et |
| Port görünmüyor | Kablo sadece şarj kablosu olabilir, ya da **CP2102 / CH340** sürücüsünü kurman gerekiyor |
| Yükleme sırasında "Connecting...." deyip kalıyor | Yükleme başlayınca karttaki **BOOT** butonuna 1-2 saniye basılı tut |
| `odam.local` açılmıyor | Android'de genelde çalışmaz, IP adresini kullan |

## 🔧 Özelleştirme

- **DHT22 kullanmak için:** `#define DHT_TIP DHT11` satırını `DHT22` yap.
- **Farklı pin kullanmak için:** `#define DHT_PIN 4` satırındaki numarayı değiştir.
- **Adresi değiştirmek için:** `MDNS.begin("odam")` satırındaki ismi değiştir.

---

Sorun yaşarsan Instagram'dan **[@esp5.3](https://www.instagram.com/esp5.3/)** hesabına yaz ya da bu repoda *Issue* aç. Beğendiysen ⭐ vermeyi unutma!
