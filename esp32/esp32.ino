#include <WiFi.h>
#include <PubSubClient.h>
#include <ArduinoJson.h>
#include <Adafruit_MPU6050.h>
#include <Adafruit_Sensor.h>
#include <Wire.h>

// -------- WIFI --------
const char* ssid = "Pro";
const char* password = "62812378";

// -------- MQTT --------
const char* mqtt_server = "172.21.255.149";
const char* TREMOR_TOPIC = "iot/data/tremor";
const char* HYDRATION_TOPIC = "iot/data/hydration";

// -------- PINS --------
#define GSR_PIN 34
#define SDA_PIN 21
#define SCL_PIN 22

WiFiClient espClient;
PubSubClient client(espClient);
Adafruit_MPU6050 mpu;

unsigned long lastSend = 0;

// -------- WIFI CONNECT --------
void connectWiFi() {
  Serial.print("Connecting WiFi");
  WiFi.begin(ssid, password);
  unsigned long start = millis();
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
    if (millis() - start > 20000) {
      Serial.println("\nWiFi failed!");
      return;
    }
  }
  Serial.println("\nWiFi connected!");
  Serial.print("ESP32 IP: ");
  Serial.println(WiFi.localIP());
}

// -------- MQTT CONNECT --------
void reconnectMQTT() {
  while (!client.connected()) {
    Serial.print("Connecting MQTT...");
    if (client.connect("ESP32_HEALTH")) {
      Serial.println("Connected!");
    } else {
      Serial.print("Failed rc=");
      Serial.println(client.state());
      delay(3000);
    }
  }
}

void setup() {
  Serial.begin(115200);
  delay(1000);

  // I2C
  Wire.begin(SDA_PIN, SCL_PIN);

  // MPU6050
  if (!mpu.begin()) {
    Serial.println("❌ MPU6050 NOT FOUND");
    while (1);
  }
  Serial.println("✅ MPU6050 OK");

  connectWiFi();
  client.setServer(mqtt_server, 1883);
}

void loop() {
  if (!client.connected()) reconnectMQTT();
  client.loop();

  if (millis() - lastSend > 2000) {
    lastSend = millis();

    // ===== MPU =====
    sensors_event_t a, g, t;
    mpu.getEvent(&a, &g, &t);

    float tremor = sqrt(
      a.acceleration.x * a.acceleration.x +
      a.acceleration.y * a.acceleration.y +
      a.acceleration.z * a.acceleration.z
    );

    // ===== GSR =====
    int gsr = analogRead(GSR_PIN);

    // ===== SEND TREMOR =====
    StaticJsonDocument<128> tremorDoc;
    tremorDoc["device"] = "ESP32_REAL";
    tremorDoc["tremor_score"] = tremor;

    char tremorBuf[128];
    serializeJson(tremorDoc, tremorBuf);
    client.publish(TREMOR_TOPIC, tremorBuf);

    // ===== SEND HYDRATION =====
    StaticJsonDocument<128> hydDoc;
    hydDoc["device"] = "ESP32_REAL";
    hydDoc["se_impedance"] = gsr;

    char hydBuf[128];
    serializeJson(hydDoc, hydBuf);
    client.publish(HYDRATION_TOPIC, hydBuf);

    // ===== SERIAL =====
    Serial.print("🫨 Tremor: ");
    Serial.print(tremor, 2);
    Serial.print(" | 💧 GSR: ");
    Serial.println(gsr);
  }
}
