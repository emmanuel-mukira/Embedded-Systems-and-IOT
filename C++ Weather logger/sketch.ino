#include <WiFi.h>
#include <PubSubClient.h>
#include "DHT.h"

// --- Configuration ---
const char* ssid = "Wokwi-GUEST";     // Use your actual SSID for physical hardware
const char* password = "";             // Use your actual password
const char* mqtt_server = "broker.mqttdashboard.com";

// Use the unique IDs we discussed to avoid disconnections
const char* mqtt_client_id = "emmanuel-gichigo-cpp-9922"; 
const char* mqtt_topic = "emmanuel-weather-123";

#define DHTPIN 15
#define DHTTYPE DHT22

DHT dht(DHTPIN, DHTTYPE);
WiFiClient espClient;
PubSubClient client(espClient);

float prev_temp = -999;
float prev_hum = -999;

void setup_wifi() {
  delay(10);
  Serial.print("\nConnecting to WiFi");
  WiFi.mode(WIFI_STA);
  WiFi.begin(ssid, password);

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println(" Connected!");
}

void reconnect() {
  while (!client.connected()) {
    Serial.print("Connecting to MQTT... ");
    if (client.connect(mqtt_client_id)) {
      Serial.println("Connected!");
    } else {
      Serial.print("failed, rc=");
      Serial.print(client.state());
      Serial.println(" try again in 5 seconds");
      delay(5000);
    }
  }
}

void setup() {
  Serial.begin(115200);
  dht.begin();
  setup_wifi();
  client.setServer(mqtt_server, 1883);
}

void loop() {
  if (!client.connected()) {
    reconnect();
  }
  client.loop();

  float h = dht.readHumidity();
  float t = dht.readTemperature();

  if (isnan(h) || isnan(t)) {
    Serial.println("Failed to read from DHT sensor!");
    return;
  }

  // Only publish if data has changed
  if (t != prev_temp || h != prev_hum) {
    Serial.print("Updated! Reporting to: ");
    Serial.println(mqtt_topic);

    // Create JSON string
    String payload = "{\"temp\": " + String(t) + ", \"humidity\": " + String(h) + "}";
    Serial.println(payload);

    client.publish(mqtt_topic, payload.c_str());

    prev_temp = t;
    prev_hum = h;
  } else {
    Serial.println("No change");
  }

  delay(2000); // DHT22 needs ~2 seconds between readings
}