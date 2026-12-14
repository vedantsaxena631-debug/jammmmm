/*
  AirScout Wi-Fi scanner firmware
  Target: classic ESP32 boards with Arduino-ESP32 core 2.x and its bundled BLE library.
  Install ArduinoJson is not required; JSON is encoded directly below.

  Fill in the Wi-Fi credentials, flash the sketch, then enter the printed
  http://<ESP32-IP> address in AirScout's Connect over Wi-Fi dialog.
*/

#include <WiFi.h>
#include <WebServer.h>
#include <BLEDevice.h>
#include <BLEScan.h>
#include <BLEAdvertisedDevice.h>

const char *WIFI_SSID = "YOUR_WIFI_NAME";
const char *WIFI_PASSWORD = "YOUR_WIFI_PASSWORD";

WebServer server(80);
BLEScan *bleScan = nullptr;
String latestScanJson;
uint32_t lastScanAt = 0;
const uint32_t SCAN_INTERVAL_MS = 5000;

String jsonEscape(const String &input) {
  String escaped;
  escaped.reserve(input.length() + 8);
  for (size_t i = 0; i < input.length(); i++) {
    const char c = input[i];
    if (c == '"' || c == '\\') {
      escaped += '\\';
      escaped += c;
    } else if (c == '\n') {
      escaped += "\\n";
    } else if (c == '\r') {
      escaped += "\\r";
    } else if (c == '\t') {
      escaped += "\\t";
    } else if (static_cast<uint8_t>(c) >= 0x20) {
      escaped += c;
    }
  }
  return escaped;
}

String securityName(wifi_auth_mode_t mode) {
  switch (mode) {
    case WIFI_AUTH_OPEN: return "Open";
    case WIFI_AUTH_WEP: return "WEP";
    case WIFI_AUTH_WPA_PSK: return "WPA";
    case WIFI_AUTH_WPA2_PSK: return "WPA2";
    case WIFI_AUTH_WPA_WPA2_PSK: return "WPA/WPA2";
    case WIFI_AUTH_WPA2_ENTERPRISE: return "WPA2 Enterprise";
    case WIFI_AUTH_WPA3_PSK: return "WPA3";
    case WIFI_AUTH_WPA2_WPA3_PSK: return "WPA2/WPA3";
    default: return "Unknown";
  }
}

String buildScanJson() {
  String body;
  body.reserve(4096);
  body = "{\"wifi\":[";

  const int networkCount = WiFi.scanNetworks(false, true);
  for (int i = 0; i < networkCount; i++) {
    if (i) body += ',';
    body += "{\"ssid\":\"" + jsonEscape(WiFi.SSID(i)) + "\"";
    body += ",\"bssid\":\"" + jsonEscape(WiFi.BSSIDstr(i)) + "\"";
    body += ",\"rssi\":" + String(WiFi.RSSI(i));
    body += ",\"channel\":" + String(WiFi.channel(i));
    body += ",\"security\":\"" + securityName(WiFi.encryptionType(i)) + "\"}";
  }
  WiFi.scanDelete();

  body += "],\"bluetooth\":[";
  BLEScanResults results = bleScan->start(3, false);
  const int deviceCount = results.getCount();
  for (int i = 0; i < deviceCount; i++) {
    BLEAdvertisedDevice device = results.getDevice(i);
    if (i) body += ',';
    const String name = device.haveName() ? String(device.getName().c_str()) : String("Unnamed BLE device");
    body += "{\"name\":\"" + jsonEscape(name) + "\"";
    body += ",\"address\":\"" + jsonEscape(String(device.getAddress().toString().c_str())) + "\"";
    body += ",\"rssi\":" + String(device.getRSSI());
    body += ",\"type\":\"BLE device\"}";
  }
  bleScan->clearResults();
  body += "]}";
  return body;
}

void handleScan() {
  server.sendHeader("Access-Control-Allow-Origin", "*");
  server.sendHeader("Access-Control-Allow-Methods", "GET, OPTIONS");
  server.sendHeader("Access-Control-Allow-Headers", "Content-Type");
  server.sendHeader("Cache-Control", "no-store");
  server.send(200, "application/json; charset=utf-8", latestScanJson);
}

void handleOptions() {
  server.sendHeader("Access-Control-Allow-Origin", "*");
  server.sendHeader("Access-Control-Allow-Methods", "GET, OPTIONS");
  server.sendHeader("Access-Control-Allow-Headers", "Content-Type");
  server.send(204);
}

void setup() {
  Serial.begin(115200);
  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  Serial.print("Connecting to Wi-Fi");
  while (WiFi.status() != WL_CONNECTED) {
    delay(400);
    Serial.print('.');
  }
  Serial.println();
  Serial.print("AirScout address: http://");
  Serial.println(WiFi.localIP());

  BLEDevice::init("");
  bleScan = BLEDevice::getScan();
  bleScan->setActiveScan(true);
  bleScan->setInterval(100);
  bleScan->setWindow(99);

  server.on("/api/scan", HTTP_GET, handleScan);
  server.on("/api/scan", HTTP_OPTIONS, handleOptions);
  server.on("/", HTTP_GET, []() {
    server.sendHeader("Access-Control-Allow-Origin", "*");
    server.send(200, "text/plain; charset=utf-8", "AirScout ESP32 scan API. GET /api/scan");
  });
  server.begin();
  Serial.println("AirScout scan API ready");
  latestScanJson = buildScanJson();
  lastScanAt = millis();
  Serial.println(latestScanJson);
}

void loop() {
  server.handleClient();
  if (WiFi.status() != WL_CONNECTED) return;
  if (millis() - lastScanAt >= SCAN_INTERVAL_MS) {
    latestScanJson = buildScanJson();
    lastScanAt = millis();
    Serial.println(latestScanJson);
  }
}
