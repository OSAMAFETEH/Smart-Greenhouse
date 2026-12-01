#include <WiFi.h>
#include <HTTPClient.h>
#include "DHTesp.h"

// ===== الإعدادات =====
const char* WIFI_SSID  = "Wokwi-GUEST";
const char* WIFI_PASS  = "";
const char* SERVER_URL = "https://webhook.site/7bcfc955-6330-4b5a-b654-41d88cd1d9ca";
const bool  SEND_TO_BACKEND = true;   // خليها true لما الـ Backend يجهز

#define DHT_PIN  15
#define LDR_PIN  34
#define SOIL_PIN 35

DHTesp dht;

void setup() {
  Serial.begin(115200);
  analogReadResolution(12);
  dht.setup(DHT_PIN, DHTesp::DHT22);
  delay(2000);

  if (SEND_TO_BACKEND) {
    WiFi.begin(WIFI_SSID, WIFI_PASS);
    Serial.print("Connecting to WiFi");
    while (WiFi.status() != WL_CONNECTED) {
      delay(500);
      Serial.print(".");
    }
    Serial.println("\nWiFi connected");
  }

  Serial.println("Smart Greenhouse - Sensor Reading");
}

void loop() {
  TempAndHumidity data = dht.getTempAndHumidity();

  int lightRaw = analogRead(LDR_PIN);
  int soilRaw  = analogRead(SOIL_PIN);

  float lightPercent = (lightRaw / 4095.0) * 100.0;
  float soilPercent  = (soilRaw  / 4095.0) * 100.0;

  Serial.println("-------------------------");

  if (isnan(data.temperature) || isnan(data.humidity)) {
    Serial.println("DHT22 reading failed!");
    delay(2000);
    return;   // ما نبعتش قراءة ناقصة
  }

  Serial.printf("Temperature: %.1f C\n", data.temperature);
  Serial.printf("Humidity: %.1f %%\n", data.humidity);
  Serial.printf("Light Raw: %d -> %.1f %%\n", lightRaw, lightPercent);
  Serial.printf("Soil Raw: %d -> %.1f %%\n", soilRaw, soilPercent);

  if (SEND_TO_BACKEND && WiFi.status() == WL_CONNECTED) {
    char body[200];
    snprintf(body, sizeof(body),
      "{\"temperature\":%.1f,\"humidity\":%.1f,\"light_intensity\":%.1f,"
      "\"soil_moisture\":%.1f,\"source\":\"hardware\"}",
      data.temperature, data.humidity, lightPercent, soilPercent);

    HTTPClient http;
    http.begin(SERVER_URL);
    http.addHeader("Content-Type", "application/json");
    int code = http.POST(body);
    Serial.printf("POST %d\n", code);
    http.end();
  }

  delay(2000);
}