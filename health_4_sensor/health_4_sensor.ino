#include <Wire.h>

// -------- MAX30102 --------
#include "MAX30105.h"
#include "heartRate.h"

// -------- MLX90614 --------
#include <Adafruit_MLX90614.h>

// -------- DHT --------
#include "DHT.h"

// ---------- DEFINES ----------
#define PULSE_PIN A0
#define DHTPIN D4
#define DHTTYPE DHT11

// ---------- OBJECTS ----------
MAX30105 max30102;
Adafruit_MLX90614 mlx;
DHT dht(DHTPIN, DHTTYPE);

// ---------- VARIABLES ----------
unsigned long lastPulseTime = 0;
unsigned long lastHeartBeat = 0;
unsigned long lastPrint = 0;

bool pulseHigh = false;

int pulseRate = 0;          // from pulse sensor
float heartRate = 0;        // from MAX30102
float avgHeartRate = 0;
float spo2 = 0;

// ---------- SETUP ----------
void setup() {
  Serial.begin(115200);

  Wire.begin(D2, D1);
  Wire.setClock(100000);

  // ---- MAX30102 ----
  if (!max30102.begin(Wire, I2C_SPEED_STANDARD)) {
    Serial.println("MAX30102 INIT FAILED");
    while (1);
  }

  max30102.setup();
  max30102.setPulseAmplitudeIR(0x7F);
  max30102.setPulseAmplitudeRed(0x3F);
  max30102.setPulseAmplitudeGreen(0);

  // ---- MLX90614 ----
  if (!mlx.begin()) {
    Serial.println("MLX90614 INIT FAILED");
    while (1);
  }

  // ---- DHT ----
  dht.begin();

  Serial.println("System Ready");
  Serial.println("Pulse Sensor → Pulse Rate");
  Serial.println("MAX30102 → Heart Rate + SpO2");
}

// ---------- LOOP ----------
void loop() {
  yield();   // ESP8266 watchdog safe
  unsigned long now = millis();

  // ===== ANALOG PULSE SENSOR (Pulse Rate) =====
  int pulseValue = analogRead(PULSE_PIN);

  if (pulseValue > 550 && !pulseHigh) {
    pulseHigh = true;

    if (lastPulseTime > 0) {
      int bpm = 60000 / (now - lastPulseTime);
      if (bpm > 40 && bpm < 180) {
        pulseRate = bpm;
      }
    }
    lastPulseTime = now;
  }

  if (pulseValue < 500) {
    pulseHigh = false;
  }

  // ===== MAX30102 (Heart Rate + SpO2) =====
  long irValue = max30102.getIR();
  long redValue = max30102.getRed();

  // Heart Rate from MAX30102
  if (checkForBeat(irValue)) {
    long delta = now - lastHeartBeat;
    lastHeartBeat = now;

    float bpm = 60.0 / (delta / 1000.0);
    if (bpm > 40 && bpm < 180) {
      avgHeartRate = (avgHeartRate == 0)
                       ? bpm
                       : (avgHeartRate * 0.7 + bpm * 0.3);
    }
  }

  // SpO2 (approximation)
  if (irValue > 5000 && redValue > 5000) {
    float ratio = (float)redValue / (float)irValue;
    spo2 = 110.0 - (25.0 * ratio);
    spo2 = constrain(spo2, 0, 100);
  }

  // ===== PRINT ONCE PER SECOND =====
  if (now - lastPrint >= 1000) {
    lastPrint = now;

    float roomTemp = dht.readTemperature();
    float humidity = dht.readHumidity();
    float bodyTemp = mlx.readObjectTempC();

    Serial.println("======= HEALTH DATA =======");

    Serial.print("Pulse Rate (Analog): ");
    Serial.print(pulseRate);
    Serial.println(" BPM");

    Serial.print("Heart Rate (MAX30102): ");
    Serial.print(avgHeartRate, 1);
    Serial.println(" BPM");

    Serial.print("SpO2: ");
    Serial.print(spo2, 1);
    Serial.println(" %");

    if (!isnan(roomTemp) && !isnan(humidity)) {
      Serial.print("Room Temp: ");
      Serial.print(roomTemp);
      Serial.print(" C | Humidity: ");
      Serial.print(humidity);
      Serial.println(" %");
    } else {
      Serial.println("DHT Read Error");
    }

    Serial.print("Body Temp: ");
    Serial.print(bodyTemp);
    Serial.println(" C");

    Serial.println("===========================");
  }
}
