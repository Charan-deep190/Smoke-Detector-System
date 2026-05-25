/*
 * Smoke Detector System
 * Author: Kotakala Charandeep
 * Description: Detects smoke/gas using MQ-2 sensor and triggers alarm via buzzer and LED
 * Hardware: Arduino Uno, MQ-2 Gas Sensor (A0), Buzzer (pin 8), Red LED (pin 7), Green LED (pin 6)
 *
 * MQ-2 Sensor Wiring:
 *   VCC  → 5V
 *   GND  → GND
 *   AOUT → A0 (analog output)
 *   DOUT → D2 (digital output, optional)
 */

#define MQ2_ANALOG_PIN  A0
#define MQ2_DIGITAL_PIN 2
#define BUZZER_PIN      8
#define RED_LED_PIN     7
#define GREEN_LED_PIN   6

// Threshold — adjust after calibration (0-1023 range)
// Higher value = less sensitive, lower = more sensitive
#define SMOKE_THRESHOLD 400

// Alarm duration in milliseconds
#define ALARM_DURATION  5000

bool alarmActive = false;
unsigned long alarmStartTime = 0;
int sensorBaseline = 0;

void setup() {
  pinMode(BUZZER_PIN, OUTPUT);
  pinMode(RED_LED_PIN, OUTPUT);
  pinMode(GREEN_LED_PIN, OUTPUT);
  pinMode(MQ2_DIGITAL_PIN, INPUT);

  Serial.begin(9600);
  Serial.println("Smoke Detector System Initializing...");

  // Warm up sensor — MQ-2 needs ~20s to stabilize
  Serial.println("Warming up MQ-2 sensor (20 seconds)...");
  warmupIndicator();

  // Calibrate baseline
  sensorBaseline = calibrateSensor();
  Serial.print("Baseline smoke level: ");
  Serial.println(sensorBaseline);
  Serial.println("System ready. Monitoring...");

  digitalWrite(GREEN_LED_PIN, HIGH);  // green = safe
}

void loop() {
  int smokeLevel = analogRead(MQ2_ANALOG_PIN);
  int digitalAlert = digitalRead(MQ2_DIGITAL_PIN);

  Serial.print("Smoke Level: ");
  Serial.print(smokeLevel);
  Serial.print(" | Status: ");

  // Trigger alarm if smoke exceeds threshold OR digital pin fires
  if (smokeLevel > SMOKE_THRESHOLD || digitalAlert == HIGH) {
    Serial.println("SMOKE DETECTED! ALARM TRIGGERED!");
    triggerAlarm(smokeLevel);
  } else {
    Serial.println("Safe");
    safeMode();
  }

  delay(500);  // check every 500ms
}

// Warm up sensor with blinking indicator
void warmupIndicator() {
  for (int i = 0; i < 40; i++) {
    digitalWrite(GREEN_LED_PIN, HIGH);
    delay(250);
    digitalWrite(GREEN_LED_PIN, LOW);
    delay(250);
  }
}

// Average 50 readings for baseline calibration
int calibrateSensor() {
  long total = 0;
  for (int i = 0; i < 50; i++) {
    total += analogRead(MQ2_ANALOG_PIN);
    delay(100);
  }
  return total / 50;
}

// Trigger buzzer and red LED alarm
void triggerAlarm(int smokeLevel) {
  digitalWrite(GREEN_LED_PIN, LOW);
  digitalWrite(RED_LED_PIN, HIGH);

  // Beep buzzer in pattern
  for (int i = 0; i < 3; i++) {
    tone(BUZZER_PIN, 1000);   // 1kHz beep
    delay(300);
    noTone(BUZZER_PIN);
    delay(150);
  }

  // Log alert details
  Serial.print("Alert! Smoke value: ");
  Serial.print(smokeLevel);
  Serial.print(" | Threshold: ");
  Serial.println(SMOKE_THRESHOLD);
}

// Reset to safe/normal state
void safeMode() {
  noTone(BUZZER_PIN);
  digitalWrite(RED_LED_PIN, LOW);
  digitalWrite(GREEN_LED_PIN, HIGH);
  alarmActive = false;
}
