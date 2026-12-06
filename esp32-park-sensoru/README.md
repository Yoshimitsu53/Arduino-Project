# 🚗 ESP32 Park Sensörü (+ telefondan canlı izleme)

Arabalardaki park sensörünün masaüstü versiyonu. Ultrasonik sensör önündeki cismin mesafesini ölçer. Cisim yaklaştıkça **bip sesi hızlanır**, LED'ler **yeşil → sarı → kırmızı** yanar, 10 cm'nin altında buzzer sürekli öter.

**ESP32 bonusu:** Mesafe Wi-Fi üzerinden telefonda da canlı görünür. Ekrandaki çubuk yaklaştıkça dolar ve rengi değişir 📱

> Instagram'daki videodan geldiysen hoş geldin 👋 Daha fazla proje için: **[@esp5.3](https://www.instagram.com/esp5.3/)**
> Arduino Uno kullanıyorsan `Arduino_Uno_Versiyonu` klasörüne bak.

---

## 🧰 Malzemeler

| # | Parça | Adet |
|---|---|---|
| 1 | ESP32 DevKit | 1 |
| 2 | HC-SR04 ultrasonik mesafe sensörü | 1 |
| 3 | Buzzer (aktif ya da pasif) | 1 |
| 4 | LED: yeşil, sarı, kırmızı | 3 |
| 5 | 220 Ω direnç (LED'ler için) | 3 |
| 6 | **1 kΩ + 2 kΩ direnç** (gerilim bölücü) | 1+1 |
| 7 | Breadboard + jumper kablolar | — |

> 💡 2 kΩ direncin yoksa iki tane 1 kΩ'u seri bağlayabilirsin.

## 🔌 Bağlantı

| Parça | ESP32 |
|---|---|
| HC-SR04 **VCC** | VIN (5V) |
| HC-SR04 **GND** | GND |
| HC-SR04 **TRIG** | GPIO 13 |
| HC-SR04 **ECHO** | **1 kΩ üzerinden** GPIO 14 (GPIO 14 ile GND arasına da 2 kΩ) |
| Yeşil LED (+) | GPIO 25 (220 Ω ile) |
| Sarı LED (+) | GPIO 26 (220 Ω ile) |
| Kırmızı LED (+) | GPIO 33 (220 Ω ile) |
| Buzzer (+) | GPIO 27 |
| LED'lerin kısa bacağı (−) ve buzzer (−) | GND |

### Breadboard üzerinde

<p align="center">
  <img src="docs/breadboard_baglanti.png" width="100%" alt="ESP32 park sensörü breadboard bağlantısı">
</p>

### Şema

<p align="center">
  <img src="docs/baglanti_semasi_esp32.png" width="440" alt="ESP32 park sensörü bağlantı şeması">
</p>

### ⚠️ Gerilim bölücü neden şart?
HC-SR04 5V ile çalışır ve **ECHO** pininden 5V sinyal verir. ESP32'nin pinleri ise **3.3V** içindir. 1 kΩ + 2 kΩ dirençler bu sinyali yaklaşık 3.3V'a düşürür ve ESP32'yi korur.
3.3V ile çalışan **HC-SR04P** modelini kullanıyorsan bölücüye gerek yok, sensörü doğrudan 3V3'e bağlayabilirsin.

## 💻 Kurulum

1. Arduino IDE'de ESP32 kart paketini kur: *Araçlar → Kart → Kart Yöneticisi* → "**esp32**" (Espressif Systems). Ekstra kütüphane gerekmez.
2. `ESP32_Park_Sensoru/ESP32_Park_Sensoru.ino` dosyasını aç.
3. Telefondan izlemek istiyorsan Wi-Fi bilgilerini yaz. İstemiyorsan `WIFI_KULLAN` değerini `false` yap.
   ```cpp
   const bool  WIFI_KULLAN = true;
   const char* WIFI_ADI    = "WIFI_ADINI_YAZ";
   const char* WIFI_SIFRE  = "WIFI_SIFRENI_YAZ";
   ```
4. Kart olarak **ESP32 Dev Module**'ü seç ve **Yükle**'ye bas.
5. Seri Monitör'ü **115200 baud**'da aç ve yazan IP adresini telefonunun tarayıcısına gir. Telefon ile ESP32 aynı Wi-Fi ağında olmalı.

Wi-Fi'ye bağlanamasa bile sensör, LED'ler ve buzzer çalışmaya devam eder.

## 📏 Nasıl çalışıyor?

HC-SR04 insan kulağının duyamayacağı (40 kHz) bir ses dalgası gönderir ve yankının geri dönmesini bekler. Yankının gelme süresi **58'e bölündüğünde** mesafe santimetre cinsinden bulunur (gidiş-dönüş hesaba katılarak).

Kod her döngüde 3 ölçüm alır ve **ortancasını** kullanır, böylece ara sıra gelen hatalı ölçümler bipi bozmaz. Bip `delay()` yerine `millis()` ile yönetildiği için ölçüm hiç durmaz.

| Mesafe | LED | Ses |
|---|---|---|
| 100 cm üstü | — | Sessiz |
| 100–50 cm | 🟢 | Yavaş bip |
| 50–25 cm | 🟢🟡 | Hızlı bip |
| 25–10 cm | 🟢🟡🔴 | Çok hızlı bip |
| 10 cm altı | 🟢🟡🔴 | Sürekli ses |

## 🔧 Özelleştirme

- Eşikleri değiştirmek için `UZAK`, `ORTA`, `YAKIN`, `DUR` değerlerini düzenle.
- Bip tonunu değiştirmek için `tone(BUZZER, 2000)` satırındaki Hz değerini değiştir.

## 🛠️ Sorun giderme

| Sorun | Çözüm |
|---|---|
| Seri Monitör'de hep "olculemedi" | TRIG ile ECHO yer değiştirmiş olabilir ya da gerilim bölücü yanlış bağlı |
| Mesafe saçma değerler gösteriyor | Sensörün VCC'si **VIN (5V)**'a bağlı olmalı, 3V3'te düzgün çalışmayabilir (HC-SR04P hariç) |
| Wi-Fi'ye bağlanmıyor | ESP32 sadece **2.4 GHz** ağlara bağlanabilir |
| Yükleme "Connecting...." deyip kalıyor | Yükleme başlayınca karttaki **BOOT** butonuna 1–2 saniye basılı tut |
| Kumaş ya da elde ölçüm zıplıyor | Ses dalgası emiliyor. Düz ve sert yüzeylerde daha kararlı çalışır |

---

## 🔵 Arduino Uno versiyonu

ESP32'n yoksa Arduino Uno (ya da Nano) ile de yapabilirsin. Kodu `Arduino_Uno_Versiyonu/Park_Sensoru/Park_Sensoru.ino` klasöründe. Telefondan izleme özelliği **yok** (Uno'da Wi-Fi bulunmuyor), geri kalan her şey aynı çalışıyor.

Uno 5V ile çalıştığı için **gerilim bölücüye gerek yok**. ECHO pinini doğrudan bağlayabilirsin.

| Parça | Arduino Uno |
|---|---|
| HC-SR04 **VCC** | 5V |
| HC-SR04 **GND** | GND |
| HC-SR04 **TRIG** | D9 |
| HC-SR04 **ECHO** | D10 |
| Yeşil LED (+) | D5 (220 Ω ile) |
| Sarı LED (+) | D6 (220 Ω ile) |
| Kırmızı LED (+) | D7 (220 Ω ile) |
| Buzzer (+) | D8 |
| LED'lerin kısa bacağı (−) ve buzzer (−) | GND |

<p align="center">
  <img src="docs/baglanti_semasi_uno.png" width="440" alt="Arduino Uno park sensörü bağlantı şeması">
</p>

Kurulum: Arduino IDE'de **Arduino Uno** kartını seç, kodu yükle. Seri Monitör hızı **9600 baud**.

---

Sorun yaşarsan Instagram'dan **[@esp5.3](https://www.instagram.com/esp5.3/)** hesabına yaz ya da bu repoda *Issue* aç. Beğendiysen ⭐ vermeyi unutma!
