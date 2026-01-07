#include <Arduino.h>
#include <Adafruit_Sensor.h>
#include <DHT.h>
#include <DHT_U.h>
#include "esp_sleep.h"

#define DHTPIN   33
#define DHTTYPE  DHT11

DHT_Unified dht(DHTPIN, DHTTYPE);

void setup() {
  Serial.begin(9600);
  delay(200); // petit délai pour que le port série soit prêt

  dht.begin();
  Serial.println(F("\n--- Wake up / new measurement ---"));

  sensors_event_t event;

  // Température
  dht.temperature().getEvent(&event);
  if (isnan(event.temperature)) {
    Serial.println(F("Error reading temperature!"));
  } else {
    Serial.print(F("Temperature: "));
    Serial.print(event.temperature);
    Serial.println(F(" °C"));
  }

  // Humidité
  dht.humidity().getEvent(&event);
  if (isnan(event.relative_humidity)) {
    Serial.println(F("Error reading humidity!"));
  } else {
    Serial.print(F("Humidity: "));
    Serial.print(event.relative_humidity);
    Serial.println(F(" %"));
  }

  Serial.println(F("Going to deep sleep for 5 seconds..."));
 delay(100);
 ESP.deepSleep(5e6);
}

void loop() {
  // Vide : tout est fait dans setup() car l'ESP32 redémarre après deep sleep
}