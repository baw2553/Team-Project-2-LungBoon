#include <WiFi.h>
#include <WiFiClient.h>
#include "esp_wpa2.h"
const char* ssid = "KMITL-Legacy"; 
const char* eap_username = "67011063";
const char* eap_password = "Boom.kmitl25249";
const char* server = "10.26.11.197";
const int port = 8080;
const int trigPin = 4;
const int echoPin = 5;
long duration;
float distanceCm;
float minDistance = 9999;
float maxDistance = 0;

void setup() {
  Serial.begin(115200);
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
  WiFi.disconnect(true);
  WiFi.mode(WIFI_STA);
  esp_wifi_sta_wpa2_ent_set_identity((uint8_t *)eap_username, strlen(eap_username));
  esp_wifi_sta_wpa2_ent_set_username((uint8_t *)eap_username, strlen(eap_username));
  esp_wifi_sta_wpa2_ent_set_password((uint8_t *)eap_password, strlen(eap_password));
  esp_wifi_sta_wpa2_ent_enable();
  WiFi.begin(ssid);
  Serial.print("Connecting to WiFi");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nWiFi connected!");
}

float readDistance() {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  duration = pulseIn(echoPin, HIGH);
  return (duration * 0.0343) / 2; // cm
}

void loop() {
  distanceCm = readDistance();

  if (distanceCm < minDistance) minDistance = distanceCm;
  if (distanceCm > maxDistance) maxDistance = distanceCm;

  String json = "{";
  json += "\"id\":1,";
  json += "\"x\":" + String(distanceCm, 2) + ",";
  json += "\"y\":" + String(minDistance, 2) + ",";
  json += "\"z\":" + String(maxDistance, 2);
  json += "}";

  Serial.println(json);

  WiFiClient client;
  if (client.connect(server, port)) {
    client.println("POST /data HTTP/1.1");
    client.println("Host: " + String(server));
    client.println("Content-Type: application/json");
    client.print("Content-Length: ");
    client.println(json.length());
    client.println();
    client.println(json);
    client.stop();
    Serial.println("✅ Sent to Bridge");
  } else {
    Serial.println("❌ Connection failed");
  }

  delay(1000);
}
