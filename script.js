const ws = new WebSocket('ws://localhost:8765');

ws.onmessage = (event) => {
    const data = JSON.parse(event.data);
    document.getElementById('stress-score').textContent = `Stress Score: ${data.stress_score}%`;
    document.getElementById('heart-rate').textContent = `Heart Rate: ${data.heart_rate} BPM`;
    document.getElementById('spo2').textContent = `SpO₂: ${data.spo2}%`;
    document.getElementById('timestamp').textContent = `Last Updated: ${data.timestamp}`;
};