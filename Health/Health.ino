#include <Wire.h>
#include <Adafruit_MLX90614.h>
#include "DHT.h"

// ---------- DEFINES ----------
#define PULSE_PIN A0
#define DHTPIN D4
#define DHTTYPE DHT11    // change to DHT22 if needed

// ---------- OBJECTS ----------
Adafruit_MLX90614 mlx = Adafruit_MLX90614();
DHT dht(DHTPIN, DHTTYPE);

// ---------- VARIABLES ----------
unsigned long lastBeat = 0;
unsigned long lastRead = 0;

bool pulseHigh = false;
int bpm = 0;

// ---------- SETUP ----------
void setup() {
  Serial.begin(115200);

  Wire.begin(D2, D1);
  Wire.setClock(100000);

  if (!mlx.begin()) {
    Serial.println("MLX90614 ERROR");
    while (1);
  }

  dht.begin();

  Serial.println("System Ready");
  Serial.println("Touch pulse sensor");
}

// ---------- LOOP ----------
void loop() {
  yield();                       // watchdog safe
  unsigned long now = millis();

  // -------- Pulse Sensor (non-blocking) --------
  int pulseValue = analogRead(PULSE_PIN);

  if (pulseValue > 550 && !pulseHigh) {   // threshold
    pulseHigh = true;

    if (lastBeat > 0) {
      int currentBPM = 60000 / (now - lastBeat);
      if (currentBPM > 40 && currentBPM < 180) {
        bpm = currentBPM;
      }
    }
    lastBeat = now;
  }

  if (pulseValue < 500) {
    pulseHigh = false;
  }

  // -------- Read DHT & MLX once per second --------
  if (now - lastRead >= 1000) {
    lastRead = now;

    float roomTemp = dht.readTemperature();
    float humidity = dht.readHumidity();
    float bodyTemp = mlx.readObjectTempC();

    Serial.println("======= HEALTH DATA =======");
    Serial.print("Pulse BPM: ");
    Serial.println(bpm);

    if (!isnan(roomTemp) && !isnan(humidity)) {
      Serial.print("Room Temp: ");
      Serial.print(roomTemp);
      Serial.print(" C | Humidity: ");
      Serial.print(humidity);
      Serial.println(" %");
    } else {
      Serial.println("DHT Read Error");
    }

    Serial.print("Body Temp (MLX): ");
    Serial.print(bodyTemp);
    Serial.println(" C");
    Serial.println("===========================");
  }
}
