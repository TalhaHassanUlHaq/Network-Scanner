from flask import Flask, request, jsonify, render_template
from flask_cors import CORS
import time
import csv
import threading

app = Flask(__name__)
CORS(app)

# In-memory data store: latest scan per device
latest_scans = {}
lock = threading.Lock()

CSV_LOG_PATH = 'wifi_log.csv'  # optional logging
ENABLE_CSV_LOG = False  # set True to enable logging


def log_to_csv(payload: dict):
    if not ENABLE_CSV_LOG:
        return
    try:
        networks = payload.get('networks', [])
        device_id = payload.get('device_id')
        ts = payload.get('timestamp', int(time.time()))
        with open(CSV_LOG_PATH, 'a', newline='') as f:
            writer = csv.writer(f)
            for n in networks:
                writer.writerow([ts, device_id, n.get('ssid'), n.get('rssi'), n.get('bssid'), n.get('channel'), n.get('auth')])
    except Exception as e:
        print(f'CSV log error: {e}')


@app.route('/')
def index():
    return render_template('index.html')


@app.route('/api/upload', methods=['POST'])
def upload():
    if not request.is_json:
        return jsonify({'error': 'Expected JSON'}), 400
    payload = request.get_json()
    required = ['device_id', 'networks']
    for r in required:
        if r not in payload:
            return jsonify({'error': f'Missing field {r}'}), 400
    # Stamp server time as well
    payload['server_received'] = int(time.time())
    with lock:
        latest_scans[payload['device_id']] = payload
    log_to_csv(payload)
    return jsonify({'status': 'ok', 'count': len(payload.get('networks', []))})


@app.route('/api/latest')
def latest():
    # Combine all device scans into one list for simplicity
    with lock:
        devices = list(latest_scans.values())
    # Build flattened network list with device_id
    networks = []
    for d in devices:
        for n in d.get('networks', []):
            item = dict(n)
            item['device_id'] = d.get('device_id')
            networks.append(item)
    return jsonify({
        'devices': [d.get('device_id') for d in devices],
        'updated': max([d.get('server_received', 0) for d in devices], default=0),
        'networks': networks
    })


if __name__ == '__main__':
    # Run on all interfaces so ESP32 can reach (use laptop IP in config)
    app.run(host='0.0.0.0', port=5000, debug=True)
