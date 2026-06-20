import random

def get_physio_score():
    heart_rate = random.randint(75, 130)
    spo2 = random.randint(92, 99)
    score = 0.8 if heart_rate > 100 else 0.3
    return {"score": score, "heart_rate": heart_rate, "spo2": spo2}