#include <WiFi.h>
#include <HTTPClient.h>
#include <Wire.h>
#include "MAX30105.h"
#include "heartRate.h"

MAX30105 particleSensor;

const char* ssid = "YOUR_WIFI_SSID";           // ← CHANGE THIS
const char* password = "YOUR_WIFI_PASSWORD";   // ← CHANGE THIS

// IMPORTANT: Use the IP shown in your Flask terminal
String serverUrl = "http://10.80.10.179:5000/api/stress";

long lastBeat = 0;
float beatsPerMinute;
int beatAvg = 75;

void setup() {
  Serial.begin(115200);
  WiFi.begin(ssid, password);
  
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nWiFi Connected!");

  if (!particleSensor.begin(Wire, I2C_SPEED_FAST)) {
    Serial.println("MAX30102 Sensor not found!");
    while(1);
  }

  particleSensor.setup();
  Serial.println("MAX30102 Initialized Successfully!");
}

void loop() {
  long irValue = particleSensor.getIR();

  if (checkForBeat(irValue)) {
    long delta = millis() - lastBeat;
    lastBeat = millis();
    beatsPerMinute = 60 / (delta / 1000.0);

    if (beatsPerMinute < 255 && beatsPerMinute > 20) {
      beatAvg = (beatAvg * 9 + beatsPerMinute) / 10;
    }
  }

  // Send data to Flask every 5 seconds
  if (millis() % 5000 < 100) {
    if (WiFi.status() == WL_CONNECTED) {
      HTTPClient http;
      http.begin(serverUrl);
      http.addHeader("Content-Type", "application/json");
      
      String jsonData = "{\"heart_rate\":" + String(beatAvg) + ", \"spo2\":96}";
      
      int httpResponseCode = http.POST(jsonData);
      
      if (httpResponseCode > 0) {
        Serial.println("Data sent to server successfully");
      } else {
        Serial.println("Failed to send data");
      }
      http.end();
    }
  }
  
  delay(50);
}