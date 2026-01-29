# Multi-Parameter-Health-Monitoring-System-using-ESP8266


IoT-based multi-parameter health monitoring system built using **ESP8266 (NodeMCU)**.  
The project measures **Pulse Rate, Heart Rate, SpO₂, Body Temperature, and Ambient Conditions** using multiple sensors.

The system is designed with a **step-by-step sensor validation approach**, where each sensor is tested individually before being integrated into a complete working system.

> ⚠️ This project is for **educational and prototype purposes only**.  
> It is **not intended for medical or clinical use**.

---

## ✨ Features

- ❤️ Pulse Rate using analog pulse sensor  
- ❤️ Heart Rate using MAX30102  
- 🫁 SpO₂ (blood oxygen level) using MAX30102  
- 🌡 Body Temperature using MLX90614 (non-contact)  
- 🌡 Room Temperature & Humidity using DHT11  
- 🔌 Modular testing and stable integration  
- 🧪 ESP8266-safe implementation  

---

## 🧠 Development Approach

1. Test each sensor individually  
2. Validate readings and stability  
3. Integrate multiple sensors step-by-step  
4. Build a final multi-sensor health monitoring system  

This approach improves reliability, debugging, and code clarity.

---

## 📁 Folder Structure
<img width="740" height="340" alt="image" src="https://github.com/user-attachments/assets/6092a79c-e889-41c2-8237-73bc99a2a0e4" />


---

## 🔧 Hardware Used

- ESP8266 NodeMCU  
- Analog Pulse Sensor  
- MAX30102 Pulse Oximeter  
- MLX90614 Infrared Temperature Sensor  
- DHT11 Temperature & Humidity Sensor  
- Breadboard & jumper wires  

---

## 📦 Libraries Used

- SparkFun **MAX3010x Sensor Library**
- **Adafruit MLX90614**
- **DHT Sensor Library by Adafruit**
- **Adafruit Unified Sensor**
- **Wire (I²C)**

---

## ⚠️ Limitations

- SpO₂ values are approximate  
- ESP8266 has limited resources  
- Accuracy depends on sensor placement  
- Not suitable for medical diagnosis  

---

## 🧾 Usage Notes

- Touch pulse sensor and MAX30102 gently  
- Keep finger steady for stable readings  
- MLX90614 should be used without contact  
- Initial readings may fluctuate  

---

## 🎓 Learning Outcomes

- Sensor interfacing with ESP8266  
- I²C communication  
- Analog signal processing  
- Embedded debugging  
- Real-world IoT system design  

---

## 👤 Author

**Abhijeet N. Khomane**  
BTech in Electronic & Computer Engineering  

---





