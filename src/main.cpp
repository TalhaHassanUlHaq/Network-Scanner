#include <Arduino.h>
#include <WiFi.h>
#include <HTTPClient.h>
#include "ScannerConfig.h"

// Build auth type description from wifi_auth_mode_t
static const char* authModeToStr(wifi_auth_mode_t mode) {
  switch (mode) {
    case WIFI_AUTH_OPEN: return "OPEN";
    case WIFI_AUTH_WEP: return "WEP";
    case WIFI_AUTH_WPA_PSK: return "WPA";
    case WIFI_AUTH_WPA2_PSK: return "WPA2";
    case WIFI_AUTH_WPA_WPA2_PSK: return "WPA/WPA2";
    case WIFI_AUTH_WPA2_ENTERPRISE: return "WPA2-ENT";
    case WIFI_AUTH_WPA3_PSK: return "WPA3";
    case WIFI_AUTH_WPA2_WPA3_PSK: return "WPA2/WPA3";
    case WIFI_AUTH_WAPI_PSK: return "WAPI";
    default: return "UNKNOWN";
  }
}

uint32_t lastScanMs = 0;

void connectWiFi() {
  Serial.print("Connecting to WiFi SSID: ");
  Serial.println(WIFI_SSID);
  WiFi.mode(WIFI_MODE_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASS);
  uint8_t attempts = 0;
  while (WiFi.status() != WL_CONNECTED && attempts < 60) { // ~30s max (500ms * 60)
    delay(500);
    Serial.print('.');
    attempts++;
  }
  Serial.println();
  if (WiFi.status() == WL_CONNECTED) {
    Serial.print("WiFi connected. IP: ");
    Serial.println(WiFi.localIP());
  } else {
    Serial.println("Failed to connect to WiFi.");
  }
}

String buildScanJson() {
  int16_t numNetworks = WiFi.scanNetworks(/*async*/false, /*hidden*/true);
  // Build JSON manually for minimal footprint.
  String json = "{\"device_id\":\"" + String(DEVICE_ID) + "\",\"timestamp\":" + String((uint32_t) (millis()/1000)) + ",\"networks\":[";
  for (int i = 0; i < numNetworks; i++) {
    if (i) json += ',';
    String ssid = WiFi.SSID(i);
    int32_t rssi = WiFi.RSSI(i);
    uint8_t* bssid = WiFi.BSSID(i);
    String bssidStr;
    for (int k = 0; k < 6; k++) {
      if (k) bssidStr += ':';
      char buf[3];
      sprintf(buf, "%02X", bssid[k]);
      bssidStr += buf;
    }
    int32_t channel = WiFi.channel(i);
    wifi_auth_mode_t authMode = (wifi_auth_mode_t) WiFi.encryptionType(i);
    json += "{\"ssid\":\"" + ssid + "\",\"rssi\":" + String(rssi) + ",\"bssid\":\"" + bssidStr + "\",\"channel\":" + String(channel) + ",\"auth\":\"" + authModeToStr(authMode) + "\"}";
  }
  json += "]}";
  if (DEBUG_PRINT_JSON) {
    Serial.println(json);
  }
  WiFi.scanDelete(); // free memory
  return json;
}

void postScanResult(const String& json) {
  if (WiFi.status() != WL_CONNECTED) {
    Serial.println("WiFi not connected, skipping POST.");
    return;
  }
  HTTPClient http;
  String url = String("http://") + SERVER_HOST + ":" + SERVER_PORT + "/api/upload";
  http.begin(url);
  http.addHeader("Content-Type", "application/json");
  int code = http.POST(json);
  if (code > 0) {
    Serial.print("POST /api/upload -> status: ");
    Serial.println(code);
    String resp = http.getString();
    if (resp.length()) {
      Serial.println(resp);
    }
  } else {
    Serial.print("HTTP POST failed, error: ");
    Serial.println(code);
  }
  http.end();
}

void setup() {
  Serial.begin(115200);
  delay(200);
  connectWiFi();
  lastScanMs = 0; // force immediate scan
}

void loop() {
  uint32_t now = millis();
  if (now - lastScanMs >= SCAN_INTERVAL_MS) {
    lastScanMs = now;
    Serial.println("Starting WiFi scan...");
    String payload = buildScanJson();
    postScanResult(payload);
  }
  // Small delay to yield CPU
  delay(50);
}
