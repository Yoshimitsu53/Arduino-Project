/*
  ESP32 + DHT11 — Odanın sıcaklığını ve nemini telefondan gör
  @esp5.3

  Bağlantı:
    DHT11 VCC  -> ESP32 3V3
    DHT11 GND  -> ESP32 GND
    DHT11 DATA -> ESP32 GPIO 4
  (Çıplak 4 bacaklı DHT11 kullanıyorsan DATA ile VCC arasına 10k direnç koy.
   3 bacaklı modüllerde bu direnç zaten üstünde vardır.)

  Gerekli kütüphane (Arduino IDE > Kütüphane Yöneticisi):
    "DHT sensor library" (Adafruit)  — kurarken "Adafruit Unified Sensor"ü de kur

  Kullanım:
    1) Aşağıya Wi-Fi adını ve şifreni yaz.
    2) Kartı "ESP32 Dev Module" seçip yükle.
    3) Seri monitörü 115200 baud'da aç, yazan IP adresini telefonunun tarayıcısına gir.
       (Telefon ve ESP32 aynı Wi-Fi ağında olmalı.)
*/

#include <WiFi.h>
#include <WebServer.h>
#include <ESPmDNS.h>
#include <DHT.h>

// ---- Ayarlar ----
const char* WIFI_ADI   = "WIFI_ADINI_YAZ";
const char* WIFI_SIFRE = "WIFI_SIFRENI_YAZ";

#define DHT_PIN  4
#define DHT_TIP  DHT11      // DHT22 kullanıyorsan: DHT22

DHT dht(DHT_PIN, DHT_TIP);
WebServer sunucu(80);

float sicaklik = NAN;
float nem = NAN;
unsigned long sonOkuma = 0;

// DHT11 en fazla 2 saniyede bir okunabilir
void sensoruOku() {
  if (sonOkuma != 0 && millis() - sonOkuma < 2000) return;
  sonOkuma = millis();

  float t = dht.readTemperature();
  float h = dht.readHumidity();
  if (!isnan(t) && !isnan(h)) {
    sicaklik = t;
    nem = h;
  } else {
    Serial.println("Sensor okunamadi! Kablolari kontrol et.");
  }
}

const char SAYFA[] = R"rawliteral(
<!DOCTYPE html>
<html lang="tr">
<head>
<meta charset="utf-8">
<meta name="viewport" content="width=device-width, initial-scale=1">
<title>Odam</title>
<style>
  body { margin:0; min-height:100vh; display:flex; flex-direction:column; align-items:center;
         justify-content:center; gap:18px; background:#0b1220; color:#e8eefc;
         font-family:-apple-system, Segoe UI, Roboto, sans-serif; }
  h1 { font-size:20px; font-weight:600; color:#8fa3c7; margin:0 0 6px; }
  .kart { width:78vw; max-width:340px; padding:22px; border-radius:22px; background:#141e33;
          box-shadow:0 8px 30px rgba(0,0,0,.35); text-align:center; }
  .etiket { font-size:15px; color:#8fa3c7; }
  .deger { font-size:56px; font-weight:700; margin-top:4px; }
  #t { color:#ff8a3d; }  #h { color:#38c6ff; }
  .alt { font-size:12px; color:#5d6f91; }
</style>
</head>
<body>
  <h1>ESP32 Oda Sensörü</h1>
  <div class="kart"><div class="etiket">Sıcaklık</div><div class="deger" id="t">--</div></div>
  <div class="kart"><div class="etiket">Nem</div><div class="deger" id="h">--</div></div>
  <div class="alt" id="durum">bağlanıyor...</div>
<script>
async function guncelle() {
  try {
    const r = await fetch('/veri');
    const d = await r.json();
    document.getElementById('t').textContent = d.sicaklik === null ? '--' : d.sicaklik.toFixed(1) + ' °C';
    document.getElementById('h').textContent = d.nem === null ? '--' : '%' + Math.round(d.nem);
    document.getElementById('durum').textContent = 'son güncelleme: ' + new Date().toLocaleTimeString('tr-TR');
  } catch (e) {
    document.getElementById('durum').textContent = 'ESP32 ile bağlantı yok';
  }
}
guncelle();
setInterval(guncelle, 2000);
</script>
</body>
</html>
)rawliteral";

void anaSayfa() {
  sunucu.send(200, "text/html; charset=utf-8", SAYFA);
}

void veriGonder() {
  sensoruOku();
  String json = "{\"sicaklik\":";
  json += isnan(sicaklik) ? "null" : String(sicaklik, 1);
  json += ",\"nem\":";
  json += isnan(nem) ? "null" : String(nem, 0);
  json += "}";
  sunucu.send(200, "application/json", json);
}

void setup() {
  Serial.begin(115200);
  dht.begin();

  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_ADI, WIFI_SIFRE);
  Serial.print("Wi-Fi'ye baglaniliyor");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println();
  Serial.print("Baglandi! Telefonundan su adrese gir: http://");
  Serial.println(WiFi.localIP());

  if (MDNS.begin("odam")) {
    Serial.println("Ya da: http://odam.local  (iPhone ve bilgisayarda calisir)");
  }

  sunucu.on("/", anaSayfa);
  sunucu.on("/veri", veriGonder);
  sunucu.begin();
}

void loop() {
  sunucu.handleClient();
  sensoruOku();
}
