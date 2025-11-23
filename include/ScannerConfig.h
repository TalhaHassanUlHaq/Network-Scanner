#pragma once
/**
 * ScannerConfig.h
 * ------------------------------------------------------------------
 * Fill in your WiFi credentials and server endpoint configuration.
 * The ESP32-C3 will connect to WiFi, perform periodic passive scans
 * (blocking scan via Arduino WiFi API), then POST JSON results to
 * http://SERVER_HOST:SERVER_PORT/api/upload
 *
 * JSON payload example:
 * {
 *   "device_id": "c3-node-1",
 *   "timestamp": 1732310400,
 *   "networks": [
 *     {"ssid":"MyAP","rssi":-50,"bssid":"AA:BB:CC:DD:EE:FF","channel":6,"auth":"WPA2"},
 *     {"ssid":"Guest","rssi":-70,"bssid":"11:22:33:44:55:66","channel":1,"auth":"OPEN"}
 *   ]
 * }
 */

// --- WiFi credentials ---
// Replace with your WiFi network credentials used for uplink.
static const char* WIFI_SSID = "Umair wifi 2";      
static const char* WIFI_PASS = "umair_007";  

// --- Laptop server endpoint configuration ---
// Use the laptop's local IP (e.g. "192.168.1.42") or hostname reachable on LAN.
static const char* SERVER_HOST = "192.168.110.121";  
static const uint16_t SERVER_PORT = 5000;           

// Unique identifier for this ESP32 device (for future multi-device support)
static const char* DEVICE_ID = "c3-node-1";

// Scan interval (milliseconds). 5000ms = 5 seconds.
static const uint32_t SCAN_INTERVAL_MS = 5000;

// Optional: set to true to also print JSON to Serial for debugging.
static const bool DEBUG_PRINT_JSON = true;
