from flask import Flask, jsonify, request
from datetime import datetime
import random

app = Flask(__name__)

# Global variables to store latest sensor data
latest_data = {
    "heart_rate": 75,
    "spo2": 96,
    "stress_score": 45.0
}

def fuse_data(physio_score, facial_score, vocal_score, survey_score):
    fused = (0.5 * physio_score) + (0.3 * facial_score) + (0.15 * vocal_score) + (0.05 * survey_score)
    return round(min(max(fused, 0), 1) * 100, 2)

@app.route('/api/stress', methods=['GET', 'POST'])
def get_stress_score():
    global latest_data
    
    if request.method == 'POST':
        data = request.get_json()
        if data:
            latest_data["heart_rate"] = data.get("heart_rate", latest_data["heart_rate"])
            latest_data["spo2"] = data.get("spo2", latest_data["spo2"])
    
    # Simulate other modalities
    facial_score = 0.67
    vocal_score = 0.68
    survey_score = 0.75
    
    physio_score = 0.8 if latest_data["heart_rate"] > 100 else 0.3
    
    stress_score = fuse_data(physio_score, facial_score, vocal_score, survey_score)
    
    result = {
        "timestamp": datetime.now().isoformat(),
        "stress_score": stress_score,
        "heart_rate": latest_data["heart_rate"],
        "spo2": latest_data["spo2"]
    }
    return jsonify(result)

if __name__ == '__main__':
    app.run(debug=True, host='0.0.0.0', port=5000)