#include <WiFi.h>
#include <WiFiClientSecure.h>
#include <PubSubClient.h>
#include <ArduinoJson.h>
#include "DHT.h"

// ==========================
// Pin Definition
// ==========================
#define DHTPIN 15
#define DHTTYPE DHT22
#define LDRPIN 34
#define RELAYPIN 2

// ==========================
// WiFi Configuration
// ==========================
const char* ssid = "Wokwi-GUEST";
const char* password = "";

// ==========================
// HiveMQ Cloud Configuration
// ==========================
const char* mqtt_server = "296153f3427d471c860b0d3a61f9d1d0.s1.eu.hivemq.cloud";
const int mqtt_port = 8883;
const char* mqtt_user = "device01";
const char* mqtt_pass = "Ahsiap23";

// ==========================
// MQTT Topics
// ==========================
const char* topic_pub = "iot/esp32/data";
const char* topic_sub = "iot/backend/data";

// ==========================
WiFiClientSecure espClient;
PubSubClient client(espClient);
DHT dht(DHTPIN, DHTTYPE);

unsigned long lastMsg = 0;

// ==========================
// Setup WiFi
// ==========================
void setup_wifi() {
  Serial.print("Connecting to ");
  Serial.println(ssid);
  WiFi.begin(ssid, password);

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("\nWiFi connected!");
  Serial.print("IP Address: ");
  Serial.println(WiFi.localIP());
}

// ==========================
// MQTT Callback
// ==========================
void callback(char* topic, byte* message, unsigned int length) {
  Serial.print("Pesan dari topic: ");
  Serial.println(topic);

  String payload;
  for (int i = 0; i < length; i++) {
    payload += (char)message[i];
  }
  Serial.println("Payload: " + payload);

  // Bisa buat kendali relay lewat MQTT
  if (String(topic) == topic_sub) {
    if (payload == "ON") {
      digitalWrite(RELAYPIN, HIGH);
      Serial.println("Pompa dinyalakan via MQTT!");
    } else if (payload == "OFF") {
      digitalWrite(RELAYPIN, LOW);
      Serial.println("Pompa dimatikan via MQTT!");
    }
  }
}

// ==========================
// Reconnect MQTT
// ==========================
void reconnect() {
  while (!client.connected()) {
    Serial.print("Menghubungkan ke HiveMQ Cloud...");
    if (client.connect("ESP32Client", mqtt_user, mqtt_pass)) {
      Serial.println("Terhubung!");
      client.subscribe(topic_sub);
    } else {
      Serial.print("Gagal, rc=");
      Serial.print(client.state());
      Serial.println(" — Coba lagi dalam 5 detik.");
      delay(5000);
    }
  }
}

// ==========================
// Setup
// ==========================
void setup() {
  Serial.begin(115200);
  pinMode(RELAYPIN, OUTPUT);
  dht.begin();
  setup_wifi();

  // ⚠️ Gunakan setInsecure() agar Wokwi bisa konek TLS tanpa sertifikat
  espClient.setInsecure();  // Jangan pakai setCACert() di Wokwi

  client.setServer(mqtt_server, mqtt_port);
  client.setCallback(callback);
}

// ==========================
// Main Loop
// ==========================
void loop() {
  if (!client.connected()) reconnect();
  client.loop();

  unsigned long now = millis();
  if (now - lastMsg > 5000) {
    lastMsg = now;

    float suhu = dht.readTemperature();
    float hum = dht.readHumidity();
    int lux = analogRead(LDRPIN);

    if (isnan(suhu) || isnan(hum)) {
      Serial.println("Gagal baca sensor!");
      return;
    }

    StaticJsonDocument<200> doc;
    doc["suhu"] = suhu;
    doc["humidity"] = hum;
    doc["lux"] = lux;
    doc["timestamp"] = millis();

    char buffer[256];
    serializeJson(doc, buffer);

    client.publish(topic_pub, buffer);
    Serial.print("Kirim ke HiveMQ Cloud: ");
    Serial.println(buffer);

    // Logika kontrol pompa otomatis
    if (hum < 40) {
      digitalWrite(RELAYPIN, HIGH);
      Serial.println("Pompa ON (kelembapan rendah)");
    } else {
      digitalWrite(RELAYPIN, LOW);
      Serial.println("Pompa OFF (kelembapan normal)");
    }
  }
}
