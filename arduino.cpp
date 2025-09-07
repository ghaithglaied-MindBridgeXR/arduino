#include <WiFi.h> // For ESP32. Use <ESP8266WiFi.h> for ESP8266
#include <HTTPClient.h> // The `HTTPClient` library is simpler for these boards.
#include <ArduinoJson.h> // A popular library for building and parsing JSON on Arduino.

// WiFi credentials
const char* ssid = "YOUR_SSID";
const char* password = "YOUR_PASSWORD";

// API endpoint
const char* api_url = "https://your-api-url.com/api/sensors";

void setup() {
  Serial.begin(115200);
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(1000);
    Serial.println("Connecting to WiFi...");
  }
  Serial.println("Connected to WiFi!");
}

void loop() {
  if (WiFi.status() == WL_CONNECTED) {
    HTTPClient http;
    http.begin(api_url);
    http.addHeader("Content-Type", "application/json");

    // Build the JSON payload using ArduinoJson
    StaticJsonDocument<256> doc;
    doc["timestamp"] = "12:34:56";
    doc["sensor1"] = "221.0";
    doc["sensor2"] = "150.0";
    doc["sensor3"] = "18.5";
    doc["sensor4"] = "42.0";

    String jsonPayload;
    serializeJson(doc, jsonPayload);

    // Send the POST request
    int httpResponseCode = http.POST(jsonPayload);

    // Check the response
    if (httpResponseCode > 0) {
      Serial.printf("HTTP Response Code: %d\n", httpResponseCode);
      String responseBody = http.getString();
      Serial.println("Response: " + responseBody);
    } else {
      Serial.printf("Error on sending POST: %d\n", httpResponseCode);
    }

    http.end();
  }
  delay(10000); // Post every 10 seconds
}
