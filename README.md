# ESP32-C3 Wi-Fi Scanner Project

Real-time Wi-Fi network scanner using ESP32-C3 posting scan data to a Flask-based dashboard on your laptop.

## Features (MVP)
- ESP32-C3 periodic Wi-Fi scan (every 5s by default)
- Sends JSON via HTTP POST to laptop server (`/api/upload`)
- Flask server stores latest networks in memory
- Web dashboard (Chart.js + table) auto-refreshes every 2s

## Data Fields
Each network entry includes: `ssid`, `rssi`, `bssid`, `channel`, `auth` (+ `device_id` on server side)

## Directory Structure
```
platformio.ini
src/main.cpp              # ESP32 scanner logic
include/ScannerConfig.h    # Configuration (WiFi + server)
laptop_server/app.py       # Flask server & API endpoints
laptop_server/templates/index.html  # Dashboard HTML
laptop_server/static/dashboard.js   # Dashboard JS
laptop_server/requirements.txt      # Python deps
```

## 1. Configure ESP32
Edit `include/ScannerConfig.h`:
```cpp
static const char* WIFI_SSID = "YOUR_WIFI_SSID";
static const char* WIFI_PASS = "YOUR_WIFI_PASSWORD";
static const char* SERVER_HOST = "192.168.1.100"; // your laptop IP
static const uint16_t SERVER_PORT = 5000;
static const char* DEVICE_ID = "c3-node-1";
static const uint32_t SCAN_INTERVAL_MS = 5000; // adjust if needed
```
Find your laptop IP (Linux/macOS): `ip addr show` or `ifconfig`. On Windows: `ipconfig`.
Ensure both laptop and ESP32 are on same network.

## 2. Build & Flash ESP32
From VS Code PlatformIO or CLI:
```bash
pio run
pio run --target upload
pio device monitor -b 115200
```
You should see scan JSON and POST status codes.

## 3. Set Up Laptop Server
Create Python virtual environment (recommended):
```bash
python3 -m venv .venv
source .venv/bin/activate
pip install -r laptop_server/requirements.txt
python laptop_server/app.py
```
Server listens on `0.0.0.0:5000`.

## 4. Open Dashboard
Visit: `http://localhost:5000` in browser.
Once ESP32 starts posting, networks populate automatically.

## API Summary
- `POST /api/upload` JSON payload: `{device_id, timestamp(optional), networks:[...]}`
- `GET /api/latest` returns combined latest networks across devices

## Optional Enhancements
- Enable CSV logging: set `ENABLE_CSV_LOG = True` in `app.py`
- Add WebSocket for push updates
- Add SQLite for historical tracking & RSSI over time
- Multi-device filtering UI
- Export CSV via new endpoint
- Authentication (token on upload)

## Troubleshooting
- CORS errors: already enabled via `flask-cors`.
- No data on dashboard: check serial monitor for failed POST; verify `SERVER_HOST` matches your laptop IP.
- Memory issues: reduce scan frequency, disable JSON debug (`DEBUG_PRINT_JSON=false`).

## License
MIT (adjust as desired).
