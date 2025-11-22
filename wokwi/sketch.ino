#include <WiFi.h>
#include <PubSubClient.h>
#include "DHTesp.h"

const int DHT_PIN = 15;
const int TRIG_PIN = 5;
const int ECHO_PIN = 18;
const int LED_RED = 13;
const int LED_GREEN = 12;

DHTesp dhtSensor;

const char* ssid = "Wokwi-GUEST";
const char* password = "";
const char* mqtt_server = "test.mosquitto.org";

WiFiClient espClient;
PubSubClient client(espClient);

unsigned long lastMsg = 0;
#define MSG_BUFFER_SIZE  (50)
char msg[MSG_BUFFER_SIZE];

void setup_wifi() {
  delay(10);
  Serial.println();
  Serial.print("Connecting to ");
  Serial.println(ssid);

  WiFi.mode(WIFI_STA);
  WiFi.begin(ssid, password);

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("");
  Serial.println("WiFi connected");
  Serial.println("IP address: ");
  Serial.println(WiFi.localIP());
}

void callback(char* topic, byte* payload, unsigned int length) {
  // Not used for this project (we only publish)
}

void reconnect() {
  while (!client.connected()) {
    Serial.print("Attempting MQTT connection...");
    String clientId = "ESP32Client-";
    clientId += String(random(0xffff), HEX);
    if (client.connect(clientId.c_str())) {
      Serial.println("connected");
    } else {
      Serial.print("failed, rc=");
      Serial.print(client.state());
      Serial.println(" try again in 5 seconds");
      delay(5000);
    }
  }
}

void setup() {
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  pinMode(LED_RED, OUTPUT);
  pinMode(LED_GREEN, OUTPUT);
  
  Serial.begin(115200);
  setup_wifi();
  client.setServer(mqtt_server, 1883);
  client.setCallback(callback);
  
  dhtSensor.setup(DHT_PIN, DHTesp::DHT22);
}

float getDistance() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);
  long duration = pulseIn(ECHO_PIN, HIGH);
  return duration * 0.034 / 2;
}

void loop() {
  if (!client.connected()) {
    reconnect();
  }
  client.loop();

  unsigned long now = millis();
  if (now - lastMsg > 2000) {
    lastMsg = now;

    TempAndHumidity  data = dhtSensor.getTempAndHumidity();
    float distance = getDistance();
    
    String status = "OK";
    
    // Logic for alerts
    // If distance < 50cm, user is present. 
    // In a real scenario, we would track TIME present. 
    // For demo, let's say if Temp > 30 or Humidity < 30, it's bad.
    
    bool alert = false;
    if (data.temperature > 30 || data.humidity < 30) {
      status = "ALERT: Environment Unhealthy";
      alert = true;
    }
    
    // Simple presence logic for demo:
    // If distance < 100cm, assume user is sitting there.
    String presence = (distance < 100) ? "Detected" : "Absent";

    if (alert) {
      digitalWrite(LED_RED, HIGH);
      digitalWrite(LED_GREEN, LOW);
    } else {
      digitalWrite(LED_RED, LOW);
      digitalWrite(LED_GREEN, HIGH);
    }

    String payload = "{";
    payload += "\"temp\": " + String(data.temperature, 1) + ",";
    payload += "\"hum\": " + String(data.humidity, 1) + ",";
    payload += "\"dist\": " + String(distance, 1) + ",";
    payload += "\"presence\": \"" + presence + "\",";
    payload += "\"status\": \"" + status + "\"";
    payload += "}";

    Serial.print("Publishing message: ");
    Serial.println(payload);
    
    // Publish to a unique topic
    client.publish("ecowork/monitor/data", payload.c_str());
  }
}
