#define PULSE_PIN A0
#define THRESHOLD 750   // adjust around your baseline

unsigned long lastBeatTime = 0;
bool beatDetected = false;
int bpm = 0;

void setup() {
  Serial.begin(115200);
  Serial.println("Heart Rate Test (NodeMCU)");
}

void loop() {
  int signal = analogRead(PULSE_PIN);

  // Beat detection
  if (signal > THRESHOLD && !beatDetected) {
    beatDetected = true;
    unsigned long now = millis();

    if (lastBeatTime > 0) {
      unsigned long interval = now - lastBeatTime;
      bpm = 60000 / interval;
      Serial.print("❤️ BPM: ");
      Serial.println(bpm);
    }
    lastBeatTime = now;
  }

  if (signal < THRESHOLD) {
    beatDetected = false;
  }

  delay(5);
}
