#include <WiFi.h>
#include <WiFiClientSecure.h>
#include <HTTPClient.h>

const int adcPin = 36;  // ADC0 on ESP32 is GPIO36 (VP)

const char* ssid = "iotroam";
const char* password = "nj!bNxki94ffMAdN";

const char* serverUrl = "https://request.pulsar.datalabrotterdam.nl/bin/f7d5a24ca1ed0c749cf1bc4ab2b4814f";

void setup() {
  Serial.begin(115200);
  analogReadResolution(12);  // 12 bits resolutie

  WiFi.begin(ssid, password);

  Serial.print("Verbinden met wifi");

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println();
  Serial.print("Verbonden! IP-adres: ");
  Serial.println(WiFi.localIP());
}

void loop() {
  int adcValue = analogRead(adcPin);
  // omrekenen
  float voltage = adcValue * 3.3f / 4095.0f;
  // Serial.print("Spanning: ");
  // Serial.print(voltage, 3);
  // Serial.println(" V");
  // delay(1000);  // wacht 1 seconde

  if (WiFi.status() == WL_CONNECTED) {
    // Client voor HTTPS
    WiFiClientSecure client;

    // Alleen nodig voor verbinden met HTTPS servers zoals Pulsar IoT
    client.useBuiltinCACertBundle();

    HTTPClient http;

    String payload = "?spanning=" + String(voltage, 3); //3 is voor 3 decimalen


    if (http.begin(client, serverUrl + payload)) {
      int httpCode = http.GET();
      if (httpCode >= 200 && httpCode < 300) {
        Serial.println("Success: data sent");
      } else if (httpCode >= 400 && httpCode < 500) {
        Serial.print("HTTP error: ");
        Serial.println(httpCode);
        // krijg meer details
        String responseBody = http.getString();
        Serial.println("Server: " + responseBody);
      }

      delay(5000);
    }
  }
}