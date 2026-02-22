#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>
#include "index.h"

#define RELAY_PIN 5
#define SENSOR_PIN A0

ESP8266WebServer server(80);

const char* ssid = "Smart_Irigasi by_sabar_24";
const char* password = "12345678";

int moistureThreshold = 450;
int wateringDuration = 3;
int intervalHours = 0;

bool relayActive = false;
unsigned long relayStartMillis = 0;
unsigned long lastIntervalMillis = 0;
unsigned long intervalMillis = 0;

unsigned long lastSensorRead = 0;
int currentMoisture = 0;

// ===== SENSOR =====
int readMoisture() {
  return analogRead(SENSOR_PIN);
}

// ===== RELAY =====
void startRelay() {
  if (!relayActive) {
    relayActive = true;
    relayStartMillis = millis();
    digitalWrite(RELAY_PIN, LOW);
    Serial.println("Relay ON");
  }
}

void stopRelay() {
  if (relayActive) {
    relayActive = false;
    digitalWrite(RELAY_PIN, HIGH);
    Serial.println("Relay OFF");
  }
}

// ===== WEB =====
void handleRoot() {
  server.send_P(200, "text/html", INDEX_HTML);
}

void handleSet() {
  if (server.hasArg("durasi")) {
    wateringDuration = server.arg("durasi").toInt();
    if (wateringDuration > 3) wateringDuration = 3;
  }

  if (server.hasArg("interval")) {
    intervalHours = server.arg("interval").toInt();
    intervalMillis = intervalHours * 3600000UL;
  }

  server.send(200, "text/plain", "OK");
}

void handleManualOn() {
  startRelay();
  server.send(200, "text/plain", "OK");
}

void handleManualOff() {
  stopRelay();
  server.send(200, "text/plain", "OK");
}

void handleStatus() {
  String relayStatus = relayActive ? "ON" : "OFF";
  String response = relayStatus + "," + String(currentMoisture);
  server.send(200, "text/plain", response);
}

// ===== SETUP =====
void setup() {
  Serial.begin(115200);

  pinMode(RELAY_PIN, OUTPUT);
  digitalWrite(RELAY_PIN, HIGH);

  WiFi.mode(WIFI_AP);
  WiFi.softAP(ssid, password);

  Serial.print("IP AP: ");
  Serial.println(WiFi.softAPIP());

  server.on("/", handleRoot);
  server.on("/set", handleSet);
  server.on("/manualon", handleManualOn);
  server.on("/manualoff", handleManualOff);
  server.on("/status", handleStatus);

  server.begin();
}

// ===== LOOP =====
void loop() {
  server.handleClient();

  if (millis() - lastSensorRead > 2000) {
    currentMoisture = readMoisture();
    lastSensorRead = millis();
  }

  if (currentMoisture > moistureThreshold + 20 && !relayActive) {
    startRelay();
  }

  if (intervalHours > 0 && millis() - lastIntervalMillis >= intervalMillis) {
    startRelay();
    lastIntervalMillis = millis();
  }

  if (relayActive && millis() - relayStartMillis >= wateringDuration * 1000) {
    stopRelay();
  }
}
