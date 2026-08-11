/*
  Elderly Heart Rate Monitor
  Arduino Uno Sketch

  Knob Pin: A0
  Buzzer Pin: D3
  Red LED: D4
  Green LED: D5
  Blue LED: D6
  Yellow LED: D7
*/

const int knobPin = A0;
const int buzzerPin = 3;
const int redLedPin = 4;
const int greenLedPin = 5;
const int blueLedPin = 6;
const int yellowLedPin = 7;

const unsigned int lowBeepFrequency = 2200;
const unsigned int highBeepFrequency = 3200;
const unsigned int maxBeepFrequency = 3600;
const unsigned int zeroBeepFrequency = 1800;

const int lowThreshold = 40;
const int highThreshold = 100;
const int maxThreshold = 130;
const int zeroThreshold = 0;
const int zeroHoldThreshold = 5;

const unsigned long sampleIntervalMs = 50;
const unsigned long slowBeepOnMs = 350;
const unsigned long slowBeepOffMs = 900;
const unsigned long fastBeepOnMs = 140;
const unsigned long fastBeepOffMs = 80;

enum HeartRateMode {
  MODE_ZERO,
  MODE_LOW,
  MODE_NORMAL,
  MODE_HIGH,
  MODE_MAX
};

HeartRateMode currentMode = MODE_NORMAL;
int bpm = 0;
int lastDisplayedBpm = -1;
unsigned long lastSampleMs = 0;
unsigned long lastPatternChangeMs = 0;
bool buzzerActive = false;

void setup() {
  Serial.begin(9600);
  pinMode(buzzerPin, OUTPUT);
  pinMode(greenLedPin, OUTPUT);
  pinMode(blueLedPin, OUTPUT);
  pinMode(redLedPin, OUTPUT);
  pinMode(yellowLedPin, OUTPUT);

  Serial.println("=================================");
  Serial.println(" Elderly Heart Rate Monitor");
  Serial.println("=================================");
  Serial.println("Turn the knob to simulate BPM.");
}

void loop() {
  unsigned long now = millis();

  if (now - lastSampleMs >= sampleIntervalMs) {
    lastSampleMs = now;

    int knobValue = analogRead(knobPin);
    bpm = map(knobValue, 0, 1023, 0, 160);

    if (bpm != lastDisplayedBpm) {
      Serial.print("Simulated BPM: ");
      Serial.println(bpm);
      lastDisplayedBpm = bpm;
    }

    if (currentMode == MODE_ZERO) {
      if (bpm <= zeroHoldThreshold) {
        setMode(MODE_ZERO);
      } else if (bpm < lowThreshold) {
        setMode(MODE_LOW);
      } else if (bpm > maxThreshold) {
        setMode(MODE_MAX);
      } else if (bpm > highThreshold) {
        setMode(MODE_HIGH);
      } else {
        setMode(MODE_NORMAL);
      }
    } else if (bpm == zeroThreshold) {
      setMode(MODE_ZERO);
    } else if (bpm < lowThreshold) {
      setMode(MODE_LOW);
    } else if (bpm > maxThreshold) {
      setMode(MODE_MAX);
    } else if (bpm > highThreshold) {
      setMode(MODE_HIGH);
    } else {
      setMode(MODE_NORMAL);
    }
  }

  updateBuzzerPattern(now);
}

void setMode(HeartRateMode newMode) {
  if (newMode != currentMode) {
    currentMode = newMode;
    lastPatternChangeMs = millis();
    buzzerActive = false;
    applyLedState(false, false, false, false);

    if (currentMode == MODE_ZERO) {
      tone(buzzerPin, zeroBeepFrequency);
      buzzerActive = true;
      applyLedState(true, true, true, true);
      Serial.println("STATUS: NO HEART RATE");
      Serial.println("Action: Flatline tone and steady LEDs");
    } else if (currentMode == MODE_LOW) {
      noTone(buzzerPin);
      Serial.println("STATUS: LOW HEART RATE");
      Serial.println("Action: Blue light and slow beep pattern");
    } else if (currentMode == MODE_HIGH) {
      noTone(buzzerPin);
      Serial.println("STATUS: HIGH HEART RATE");
      Serial.println("Action: Yellow light and rapid beep pattern");
    } else if (currentMode == MODE_MAX) {
      noTone(buzzerPin);
      Serial.println("STATUS: MAX HEART RATE");
      Serial.println("Action: Red light and loud rapid beep pattern");
    } else {
      noTone(buzzerPin);
      Serial.println("STATUS: NORMAL");
    }
  }
}

void updateBuzzerPattern(unsigned long now) {
  if (currentMode == MODE_NORMAL) {
    if (buzzerActive) {
      noTone(buzzerPin);
      buzzerActive = false;
    }
    applyLedState(true, false, false, false);
    return;
  }

  if (currentMode == MODE_ZERO) {
    if (!buzzerActive) {
      applyLedState(true, true, true, true);
      tone(buzzerPin, zeroBeepFrequency);
      buzzerActive = true;
    }
    return;
  }

  unsigned long onTime = (currentMode == MODE_LOW) ? slowBeepOnMs : (currentMode == MODE_HIGH ? fastBeepOnMs : fastBeepOnMs);
  unsigned long offTime = (currentMode == MODE_LOW) ? slowBeepOffMs : (currentMode == MODE_HIGH ? fastBeepOffMs : fastBeepOffMs);

  if (buzzerActive) {
    if (now - lastPatternChangeMs >= onTime) {
      noTone(buzzerPin);
      buzzerActive = false;
      applyLedState(false, false, false, false);
      lastPatternChangeMs = now;
    }
  } else {
    if (now - lastPatternChangeMs >= offTime) {
      if (currentMode == MODE_LOW) {
        tone(buzzerPin, lowBeepFrequency);
      } else if (currentMode == MODE_HIGH) {
        tone(buzzerPin, highBeepFrequency);
      } else {
        tone(buzzerPin, maxBeepFrequency);
      }
      buzzerActive = true;
      if (currentMode == MODE_LOW) {
        applyLedState(false, true, false, false);
      } else if (currentMode == MODE_HIGH) {
        applyLedState(false, false, false, true);
      } else if (currentMode == MODE_MAX) {
        applyLedState(false, false, true, false);
      }
      lastPatternChangeMs = now;
    }
  }
}

void applyLedState(bool greenOn, bool blueOn, bool redOn, bool yellowOn) {
  digitalWrite(greenLedPin, greenOn ? HIGH : LOW);
  digitalWrite(blueLedPin, blueOn ? HIGH : LOW);
  digitalWrite(redLedPin, redOn ? HIGH : LOW);
  digitalWrite(yellowLedPin, yellowOn ? HIGH : LOW);
}