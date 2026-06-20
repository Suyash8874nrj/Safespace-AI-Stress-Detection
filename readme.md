# SafeSpace - AI-Powered Multimodal Stress Detection System

![SafeSpace Banner](https://via.placeholder.com/800x300/2c3e50/ffffff?text=SafeSpace+-+Stress+Monitor)

A **low-cost, real-time, edge-based multimodal stress detection system** built using ESP32 and Artificial Intelligence.

## ✨ Key Features

- Multimodal Fusion (Physiological + Facial + Vocal + Survey)
- Edge Computing on low-cost ESP32 microcontroller
- Real-time stress monitoring with sub-second latency
- High fused accuracy (~90%)
- Privacy-friendly (most processing done locally)
- Live web dashboard for visualization

## 🛠 Hardware Used

- ESP32 Development Board
- MAX30102 Heart Rate & SpO₂ Sensor
- Webcam (Facial Expression)
- Microphone (Vocal Analysis)

## 📁 Project Structure
Safespace-AI-Stress-Detection/
├── app.py                    # Flask Backend Server
├── models/                   # ML Model Logic
│   ├── physio.py
│   ├── facial.py
│   ├── vocal.py
│   └── survey.py
|
|── max30102_sensor.ino   # ESP32 + MAX30102 Code
|
│── index.html
│── styles.css
│── script.js
├── requirements.txt
└── README.md


### 1. Clone the Repository
```bash
git clone https://github.com/Suyash8874nrj/Safespace-AI-Stress-Detection.git
cd Safespace-AI-Stress-Detection


2. Install Dependencies
Bashpip install -r requirements.txt




3. Run the Backend
Bashpython app.py
Open your browser and visit:
http://10.80.10.179:5000 (or the IP shown in your terminal)




4. Upload Code to ESP32
Open esp32/max30102_sensor.ino in Arduino IDE
Update WiFi SSID and Password
Upload to ESP32



⚙️ Configuration
Update these values in esp32/max30102_sensor.ino:
C++const char* ssid = "YOUR_WIFI_SSID";
const char* password = "YOUR_WIFI_PASSWORD";
String serverUrl = "http://YOUR_LAPTOP_IP:5000/api/stress";




🧠 How It Works
The system uses Weighted Late Fusion:
Physiological (Heart Rate + SpO₂) → 50% weight
Facial Expressions → 30% weight
Vocal Features → 15% weight
Survey Responses → 5% weight



🛠 Tech Stack

Backend: Flask (Python)
Edge Device: ESP32 + MAX30102
ML Models: Swin Transformer, CNN-LSTM, Logistic Regression
Frontend: HTML, CSS, JavaScript



📈 Future Work

Real-time updates using WebSocket
Mobile application support
SHAP-based explainability visualization
Cloud dashboard with historical data