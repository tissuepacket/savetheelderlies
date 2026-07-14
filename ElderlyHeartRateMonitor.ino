/*
  Elderly Heart Rate Monitor
  Arduino Sketch

  Sensor Pin: A0
  Buzzer Pin: D8
*/

const int sensorPin = A0;
const int buzzerPin = 8;

const int lowThreshold = 50;
const int normalUpperThreshold = 100;
const int elevatedUpperThreshold = 120;
const int beatDetectionThreshold = 600;
const unsigned long minimumBeatSpacingMs = 300;

bool pulseHigh = false;
unsigned long lastBeatTimestampMs = 0;
int lastBpm = 0;
int lastRawSignal = 0;

void setup() {
  Serial.begin(9600);
  pinMode(buzzerPin, OUTPUT);

  Serial.println("=================================");
  Serial.println(" Elderly Heart Rate Monitor");
  Serial.println("=================================");
  Serial.println("Reading pulse sensor from A0...");
}

void loop() {
  pollSensor();
  delay(20);
}

void pollSensor() {
  lastRawSignal = analogRead(sensorPin);
  unsigned long nowMs = millis();

  if (lastRawSignal > beatDetectionThreshold) {
    if (!pulseHigh && (lastBeatTimestampMs == 0 || nowMs - lastBeatTimestampMs >= minimumBeatSpacingMs)) {
      if (lastBeatTimestampMs != 0) {
        unsigned long intervalMs = nowMs - lastBeatTimestampMs;
        if (intervalMs > 0) {
          lastBpm = 60000UL / intervalMs;
          Serial.print("Raw Signal: ");
          Serial.print(lastRawSignal);
          Serial.print(" | BPM: ");
          Serial.println(lastBpm);
          respond(lastBpm);
        }
      }

      lastBeatTimestampMs = nowMs;
      pulseHigh = true;
    }
  } else {
    pulseHigh = false;
  }
}

void respond(int bpm) {
  if (bpm < lowThreshold) {
    Serial.println("STATUS: LOW HEART RATE!");
    Serial.println("Action: Notify caregiver.");

    for (int i = 0; i < 2; i++) {
      tone(buzzerPin, 1000);
      delay(800);
      noTone(buzzerPin);
      delay(500);
    }

    Serial.println("PHONE ALERT: Low heart rate detected!");
    return;
  }

  if (bpm <= normalUpperThreshold) {
    Serial.println("STATUS: NORMAL");
    noTone(buzzerPin);
    return;
  }

  if (bpm <= elevatedUpperThreshold) {
    Serial.println("STATUS: ELEVATED HEART RATE");
    Serial.println("Action: Monitor closely.");

    for (int i = 0; i < 3; i++) {
      tone(buzzerPin, 1500);
      delay(300);
      noTone(buzzerPin);
      delay(300);
    }

    Serial.println("PHONE ALERT: Elevated heart rate.");
    return;
  }

  Serial.println("STATUS: HIGH HEART RATE!");
  Serial.println("Action: Notify caregiver immediately.");

  for (int i = 0; i < 5; i++) {
    tone(buzzerPin, 2000);
    delay(200);
    noTone(buzzerPin);
    delay(150);
  }

  Serial.println("PHONE ALERT: High heart rate detected!");
  callAmbulance(bpm);
}

void callAmbulance(int bpm) {
  Serial.print("AMBULANCE HOOK: forward emergency signal for BPM ");
  Serial.println(bpm);
  Serial.println("Replace this stub with your groupmate's ambulance-calling code.");
}