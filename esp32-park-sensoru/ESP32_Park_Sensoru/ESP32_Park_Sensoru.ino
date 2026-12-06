/*
  ESP32 Park Sensörü — mesafe azaldıkça bip hızlanır, LED'ler yeşilden kırmızıya döner
  + Bonus: mesafeyi telefondan canlı izle (Wi-Fi)
  @esp5.3

  Bağlantı:
    HC-SR04 VCC  -> VIN (5V)          HC-SR04 GND -> GND
    HC-SR04 TRIG -> GPIO 13
    HC-SR04 ECHO -> 1kΩ -> GPIO 14, ayrıca GPIO 14 -> 2kΩ -> GND   (gerilim bölücü!)
    Yeşil LED    -> GPIO 25 (220Ω direnç ile)
    Sarı LED     -> GPIO 26 (220Ω direnç ile)
    Kırmızı LED  -> GPIO 33 (220Ω direnç ile)
    Buzzer (+)   -> GPIO 27           Buzzer (-) -> GND
    LED'lerin kısa bacakları (-) -> GND

  NEDEN GERİLİM BÖLÜCÜ? HC-SR04'ün ECHO pini 5V verir, ESP32 pinleri 3.3V içindir.
  1kΩ + 2kΩ ile 5V, ~3.3V'a düşer. (3.3V ile çalışan HC-SR04P kullanıyorsan gerekmez.)

  Kütüphane gerekmez. Kart: "ESP32 Dev Module".
*/

#include <WiFi.h>
#include <WebServer.h>

// ---- Wi-Fi (telefondan izlemek istemiyorsan WIFI_KULLAN'ı false yap) ----
const bool  WIFI_KULLAN = true;
const char* WIFI_ADI    = "WIFI_ADINI_YAZ";
const char* WIFI_SIFRE  = "WIFI_SIFRENI_YAZ";

// ---- Pinler ----
const int TRIG_PIN    = 13;
const int ECHO_PIN    = 14;
const int YESIL_LED   = 25;
const int SARI_LED    = 26;
const int KIRMIZI_LED = 33;
const int BUZZER      = 27;

// ---- Mesafe eşikleri (cm) ----
const int UZAK  = 100;  // bunun üstünde sessiz
const int ORTA  = 50;
const int YAKIN = 25;
const int DUR   = 10;   // bunun altında sürekli öter

WebServer sunucu(80);
long sonMesafe = 999;
unsigned long sonBip = 0;
bool bipAcik = false;

// Tek ölçüm (cm). Yankı gelmezse -1 döner.
long tekOlcum() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);
  long sure = pulseIn(ECHO_PIN, HIGH, 30000UL);  // en fazla ~5 m bekle
  if (sure == 0) return -1;
  return sure / 58;  // 58 µs ≈ 1 cm (gidiş-dönüş)
}

// 3 ölçümün ortancası: titreşimi ve hatalı ölçümleri azaltır
long mesafeOlc() {
  long a = tekOlcum(); delay(5);
  long b = tekOlcum(); delay(5);
  long c = tekOlcum();
  if (a < 0) a = 999;
  if (b < 0) b = 999;
  if (c < 0) c = 999;
  if (a > b) { long t = a; a = b; b = t; }
  if (b > c) { long t = b; b = c; c = t; }
  if (a > b) { long t = a; a = b; b = t; }
  return b;
}

void ledleriAyarla(bool y, bool s, bool k) {
  digitalWrite(YESIL_LED, y);
  digitalWrite(SARI_LED, s);
  digitalWrite(KIRMIZI_LED, k);
}

// Bip aralığını mesafeye göre ayarla (delay kullanmadan)
void bipYonet(long cm) {
  if (cm >= UZAK) { noTone(BUZZER); bipAcik = false; return; }
  if (cm <= DUR)  { tone(BUZZER, 2000); bipAcik = true; return; }
  unsigned long aralik = map(cm, DUR, UZAK, 60, 700);  // 10 cm: 60 ms, 100 cm: 700 ms
  unsigned long simdi = millis();
  if (simdi - sonBip >= aralik) {
    sonBip = simdi;
    if (bipAcik) { noTone(BUZZER); bipAcik = false; }
    else         { tone(BUZZER, 2000); bipAcik = true; }
  }
}

// ---------- Telefon sayfası ----------
const char SAYFA[] = R"rawliteral(
<!DOCTYPE html><html lang="tr"><head><meta charset="utf-8">
<meta name="viewport" content="width=device-width, initial-scale=1"><title>Park Sensörü</title>
<style>
 body{margin:0;min-height:100vh;display:flex;flex-direction:column;align-items:center;justify-content:center;
      gap:16px;background:#0b1220;color:#e8eefc;font-family:-apple-system,Segoe UI,Roboto,sans-serif}
 h1{font-size:20px;color:#8fa3c7;margin:0}
 #cm{font-size:84px;font-weight:700}
 .bar{width:80vw;max-width:360px;height:22px;border-radius:11px;background:#1c2742;overflow:hidden}
 #dolu{height:100%;width:0;border-radius:11px;transition:width .2s,background .2s}
 #durum{font-size:22px;font-weight:600}
</style></head><body>
 <h1>ESP32 Park Sensörü</h1>
 <div id="cm">--</div>
 <div class="bar"><div id="dolu"></div></div>
 <div id="durum">bağlanıyor...</div>
<script>
async function g(){
  try{
    const d = await (await fetch('/veri')).json();
    const cm = d.cm;
    const el = document.getElementById('cm'), dolu = document.getElementById('dolu'), du = document.getElementById('durum');
    if (cm >= 999) { el.textContent = '--'; dolu.style.width = '0'; du.textContent = 'Önü boş'; return; }
    el.textContent = cm + ' cm';
    const yuzde = Math.max(0, Math.min(100, 100 - cm));
    let renk = '#3ad07a', yazi = 'Rahat';
    if (cm < 50) { renk = '#f5c542'; yazi = 'Yavaşla'; }
    if (cm < 25) { renk = '#ff4d4d'; yazi = 'Dikkat!'; }
    if (cm <= 10) { yazi = 'DUR!'; }
    dolu.style.width = yuzde + '%'; dolu.style.background = renk; el.style.color = renk; du.textContent = yazi;
  } catch(e) { document.getElementById('durum').textContent = 'ESP32 ile bağlantı yok'; }
}
setInterval(g, 200); g();
</script></body></html>
)rawliteral";

void anaSayfa()  { sunucu.send(200, "text/html; charset=utf-8", SAYFA); }
void veriGonder(){ sunucu.send(200, "application/json", String("{\"cm\":") + sonMesafe + "}"); }

void setup() {
  Serial.begin(115200);
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  pinMode(YESIL_LED, OUTPUT);
  pinMode(SARI_LED, OUTPUT);
  pinMode(KIRMIZI_LED, OUTPUT);
  pinMode(BUZZER, OUTPUT);

  if (WIFI_KULLAN) {
    WiFi.mode(WIFI_STA);
    WiFi.begin(WIFI_ADI, WIFI_SIFRE);
    Serial.print("Wi-Fi'ye baglaniliyor");
    unsigned long bas = millis();
    while (WiFi.status() != WL_CONNECTED && millis() - bas < 15000) { delay(500); Serial.print("."); }
    Serial.println();
    if (WiFi.status() == WL_CONNECTED) {
      Serial.print("Telefonundan su adrese gir: http://");
      Serial.println(WiFi.localIP());
      sunucu.on("/", anaSayfa);
      sunucu.on("/veri", veriGonder);
      sunucu.begin();
    } else {
      Serial.println("Wi-Fi'ye baglanamadi, sensor Wi-Fi'siz calismaya devam ediyor.");
    }
  }
  Serial.println("Park sensoru hazir!");
}

void loop() {
  long cm = mesafeOlc();
  sonMesafe = cm;

  if (cm >= UZAK)       ledleriAyarla(false, false, false);
  else if (cm >= ORTA)  ledleriAyarla(true,  false, false);
  else if (cm >= YAKIN) ledleriAyarla(true,  true,  false);
  else                  ledleriAyarla(true,  true,  true);

  bipYonet(cm);
  if (WIFI_KULLAN && WiFi.status() == WL_CONNECTED) sunucu.handleClient();

  static unsigned long sonYazi = 0;
  if (millis() - sonYazi > 300) {
    sonYazi = millis();
    Serial.print("Mesafe: ");
    if (cm >= 999) Serial.println("olculemedi");
    else { Serial.print(cm); Serial.println(" cm"); }
  }
  delay(20);
}
