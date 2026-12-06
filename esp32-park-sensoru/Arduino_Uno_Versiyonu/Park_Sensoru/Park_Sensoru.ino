/*
  Arduino Park Sensörü — mesafe azaldıkça bip hızlanır, LED'ler yeşilden kırmızıya döner
  @esp5.3

  Bağlantı:
    HC-SR04 VCC  -> 5V          HC-SR04 GND -> GND
    HC-SR04 TRIG -> D9          HC-SR04 ECHO -> D10
    Yeşil LED  -> D5 (220Ω direnç ile)
    Sarı LED   -> D6 (220Ω direnç ile)
    Kırmızı LED-> D7 (220Ω direnç ile)
    Buzzer (+) -> D8            Buzzer (-) -> GND
    LED'lerin kısa bacakları (-) -> GND

  Kütüphane gerekmez. Kart: Arduino Uno / Nano.
*/

// ---- Pinler ----
const int TRIG_PIN   = 9;
const int ECHO_PIN   = 10;
const int YESIL_LED  = 5;
const int SARI_LED   = 6;
const int KIRMIZI_LED = 7;
const int BUZZER     = 8;

// ---- Mesafe eşikleri (cm) ----
const int UZAK   = 100;  // bunun üstünde sessiz
const int ORTA   = 50;
const int YAKIN  = 25;
const int DUR    = 10;   // bunun altında sürekli öter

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
  return sure / 58;  // ses hızı: 58 µs ≈ 1 cm (gidiş-dönüş)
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
  if (cm >= UZAK) {                 // uzak: sessiz
    noTone(BUZZER); bipAcik = false;
    return;
  }
  if (cm <= DUR) {                  // çok yakın: sürekli
    tone(BUZZER, 2000); bipAcik = true;
    return;
  }
  // 10 cm'de 60 ms, 100 cm'de 700 ms aralık
  unsigned long aralik = map(cm, DUR, UZAK, 60, 700);
  unsigned long simdi = millis();
  if (simdi - sonBip >= aralik) {
    sonBip = simdi;
    if (bipAcik) { noTone(BUZZER); bipAcik = false; }
    else { tone(BUZZER, 2000); bipAcik = true; }
  }
}

void setup() {
  Serial.begin(9600);
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  pinMode(YESIL_LED, OUTPUT);
  pinMode(SARI_LED, OUTPUT);
  pinMode(KIRMIZI_LED, OUTPUT);
  pinMode(BUZZER, OUTPUT);
  Serial.println("Park sensoru hazir!");
}

void loop() {
  long cm = mesafeOlc();

  if (cm >= UZAK)       ledleriAyarla(false, false, false);
  else if (cm >= ORTA)  ledleriAyarla(true,  false, false);
  else if (cm >= YAKIN) ledleriAyarla(true,  true,  false);
  else                  ledleriAyarla(true,  true,  true);

  bipYonet(cm);

  static unsigned long sonYazi = 0;
  if (millis() - sonYazi > 300) {
    sonYazi = millis();
    Serial.print("Mesafe: ");
    if (cm >= 999) Serial.println("olculemedi");
    else { Serial.print(cm); Serial.println(" cm"); }
  }
  delay(20);
}
