#include <Wire.h>
#include "MAX30105.h"
#include "heartRate.h"

MAX30105 sensor;

// BPM variables
long lastBeat = 0;
float bpm = 0;
float avgBPM = 0;

// SpO2 variables
float spo2 = 0;

void setup() {
  Serial.begin(115200);
  Wire.begin(D2, D1);
  Wire.setClock(100000);

  Serial.println("Initializing MAX30102...");

  if (!sensor.begin(Wire, I2C_SPEED_STANDARD)) {
    Serial.println("❌ MAX30102 NOT FOUND");
    while (1);
  }

  sensor.setup();
  sensor.setPulseAmplitudeIR(0x7F);   // Strong IR
  sensor.setPulseAmplitudeRed(0x3F);  // Red LED
  sensor.setPulseAmplitudeGreen(0);

  Serial.println("Place finger and keep steady");
}

void loop() {
  long irValue = sensor.getIR();
  long redValue = sensor.getRed();

  // ---------- BPM ----------
  if (checkForBeat(irValue)) {
    long delta = millis() - lastBeat;
    lastBeat = millis();

    bpm = 60 / (delta / 1000.0);

    if (bpm > 40 && bpm < 180) {
      avgBPM = (avgBPM * 0.7) + (bpm * 0.3);
    }
  }

  // ---------- SpO2 (simple approximation) ----------
  if (irValue > 5000 && redValue > 5000) {
    float ratio = (float)redValue / (float)irValue;
    spo2 = 110 - 25 * ratio;
    spo2 = constrain(spo2, 0, 100);
  }

  // ---------- Output ----------
  Serial.print("❤️ BPM: ");
  Serial.print(avgBPM, 1);
  Serial.print(" | 🫁 SpO2: ");
  Serial.print(spo2, 1);
  Serial.println(" %");

  delay(200);
}
