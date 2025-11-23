const API_LATEST = '/api/latest';
let sortKey = 'rssi';
let sortAsc = false; // RSSI descending by default

const lastUpdateEl = document.getElementById('lastUpdate');
const devicesEl = document.getElementById('devices');
const tableBody = document.querySelector('#netTable tbody');
const headers = document.querySelectorAll('#netTable th');

headers.forEach(h => {
  h.addEventListener('click', () => {
    const key = h.dataset.sort;
    if (sortKey === key) {
      sortAsc = !sortAsc;
    } else {
      sortKey = key;
      sortAsc = key !== 'rssi'; // if not RSSI default ascending
    }
    renderTable(window.__latestNetworks || []);
  });
});

const ctx = document.getElementById('rssiChart').getContext('2d');
let rssiChart = new Chart(ctx, {
  type: 'bar',
  data: { labels: [], datasets: [{ label: 'RSSI (dBm)', data: [], backgroundColor: '#0d6efd' }] },
  options: {
    responsive: true,
    animation: false,
    scales: {
      y: { beginAtZero: false }
    }
  }
});

function fetchLatest() {
  fetch(API_LATEST)
    .then(r => r.json())
    .then(updateDashboard)
    .catch(err => console.error('Fetch latest error', err));
}

function updateDashboard(data) {
  devicesEl.textContent = data.devices.join(', ') || '-';
  if (data.updated) {
    const dt = new Date(data.updated * 1000);
    lastUpdateEl.textContent = dt.toLocaleTimeString();
  }
  const networks = data.networks || [];
  window.__latestNetworks = networks;
  renderTable(networks);
  renderChart(networks);
}

function renderTable(networks) {
  const sorted = networks.slice().sort((a,b) => {
    const va = a[sortKey];
    const vb = b[sortKey];
    if (sortKey === 'rssi' || sortKey === 'channel') {
      return sortAsc ? va - vb : vb - va;
    }
    // string compare
    return sortAsc ? String(va).localeCompare(String(vb)) : String(vb).localeCompare(String(va));
  });
  tableBody.innerHTML = '';
  sorted.forEach(n => {
    const tr = document.createElement('tr');
    tr.innerHTML = `<td>${escapeHtml(n.ssid)}</td>` +
      `<td>${n.rssi}</td>` +
      `<td>${n.bssid}</td>` +
      `<td>${n.channel}</td>` +
      `<td>${n.auth}</td>` +
      `<td>${n.device_id}</td>`;
    tableBody.appendChild(tr);
  });
}

function renderChart(networks) {
  // Show top 15 strongest networks by RSSI
  const strongest = networks.slice().sort((a,b) => b.rssi - a.rssi).slice(0,15);
  rssiChart.data.labels = strongest.map(n => truncateLabel(n.ssid || n.bssid));
  rssiChart.data.datasets[0].data = strongest.map(n => n.rssi);
  rssiChart.update();
}

function truncateLabel(label) {
  if (label.length > 12) return label.slice(0,10) + '…';
  return label || '(none)';
}

function escapeHtml(str) {
  return String(str).replace(/[&<>'"]/g, s => ({'&':'&amp;','<':'&lt;','>':'&gt;','\'':'&#39;','"':'&quot;'}[s]));
}

setInterval(fetchLatest, 2000); // poll
fetchLatest();
