#include "DHT.h"

#define DHTPIN 4
#define DHTTYPE DHT22

#define LED_HIJAU 27
#define LED_KUNING 14
#define LED_MERAH 12
#define RELAY 26
#define BUZZER 25

DHT dht(DHTPIN, DHTTYPE);

// Variabel simulasi suhu
float suhu = 24.0;
bool naik = true;

void setup() {
  Serial.begin(115200);
  dht.begin();

  pinMode(LED_HIJAU, OUTPUT);
  pinMode(LED_KUNING, OUTPUT);
  pinMode(LED_MERAH, OUTPUT);
  pinMode(RELAY, OUTPUT);
  pinMode(BUZZER, OUTPUT);

  digitalWrite(RELAY, LOW);
  digitalWrite(BUZZER, LOW);
}

void loop() {
  // ==== Bagian simulasi suhu naik dan turun ====
  if (naik) {
    suhu += 0.8; // suhu naik perlahan
    if (suhu > 38) naik = false; // kalau lewat 38°C, mulai turun
  } else {
    suhu -= 0.8; // suhu turun perlahan
    if (suhu < 22) naik = true; // kalau di bawah 22°C, naik lagi
  }

  // ==== Bagian logika sistem ====
  Serial.print("Suhu: ");
  Serial.print(suhu);
  Serial.println(" *C");

  if (suhu < 25) {
    // SUHU NORMAL
    digitalWrite(LED_HIJAU, HIGH);
    digitalWrite(LED_KUNING, LOW);
    digitalWrite(LED_MERAH, LOW);
    digitalWrite(RELAY, LOW);
    digitalWrite(BUZZER, LOW);
  }
  else if (suhu >= 25 && suhu < 35) {
    // SUHU WASPADA
    digitalWrite(LED_HIJAU, LOW);
    digitalWrite(LED_KUNING, HIGH);
    digitalWrite(LED_MERAH, LOW);
    digitalWrite(RELAY, LOW);
    digitalWrite(BUZZER, LOW);
  }
  else {
    // SUHU BAHAYA
    digitalWrite(LED_HIJAU, LOW);
    digitalWrite(LED_KUNING, LOW);
    digitalWrite(LED_MERAH, HIGH);
    digitalWrite(RELAY, HIGH);
    digitalWrite(BUZZER, HIGH);
  }

  delay(1000);
}
