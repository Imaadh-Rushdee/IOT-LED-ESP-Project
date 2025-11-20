#include <Arduino.h>
#include <ESP8266WiFi.h>
#include <Firebase_ESP_Client.h>

#define WIFI_SSID ""
#define WIFI_PASSWORD ""

#define API_KEY ""
#define USER_EMAIL ""
#define USER_PASSWORD ""
#define DATABASE_URL ""

FirebaseData fbdo;
FirebaseAuth auth;
FirebaseConfig config;

unsigned long prev = 0;

#define R_PIN D1
#define G_PIN D2
#define B_PIN D3

void setColor(int r, int g, int b) {
  analogWrite(R_PIN, r);
  analogWrite(G_PIN, g);
  analogWrite(B_PIN, b);
}

void setup() {
  Serial.begin(115200);

  pinMode(R_PIN, OUTPUT);
  pinMode(G_PIN, OUTPUT);
  pinMode(B_PIN, OUTPUT);

  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  while (WiFi.status() != WL_CONNECTED) delay(300);

  config.api_key = API_KEY;
  auth.user.email = USER_EMAIL;
  auth.user.password = USER_PASSWORD;
  config.database_url = DATABASE_URL;

  Firebase.begin(&config, &auth);
  fbdo.setResponseSize(2048);
}

void loop() {
  if (Firebase.ready() && (millis() - prev > 700 || prev == 0)) {
    prev = millis();

    int r = 0, g = 0, b = 0;

    Firebase.RTDB.getInt(&fbdo, "/led/r", &r);
    Firebase.RTDB.getInt(&fbdo, "/led/g", &g);
    Firebase.RTDB.getInt(&fbdo, "/led/b", &b);

    setColor(r, g, b);
  }
}