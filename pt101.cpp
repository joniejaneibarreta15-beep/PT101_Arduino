
const byte SENSOR_PIN = A1;

const byte GREEN_LED = 9;
const byte YELLOW_LED = 10;
const byte RED_LED = 11;
const byte BUZZER = 12;

const int MEDIUM_NOISE = 4;
const int HIGH_NOISE = 5;
const int QUIET_LEVEL = 3;

const unsigned long BEEP_DURATION = 150;
const unsigned long LISTEN_INTERVAL = 500;
const unsigned long QUIET_CONFIRM_TIME = 1000;

bool loudMode = false;
bool buzzerActive = false;

unsigned long beepStart = 0;
unsigned long lastBeepTime = 0;
unsigned long quietStart = 0;

void setup() {
  pinMode(GREEN_LED, OUTPUT);
  pinMode(YELLOW_LED, OUTPUT);
  pinMode(RED_LED, OUTPUT);
  pinMode(BUZZER, OUTPUT);

  noTone(BUZZER);

  Serial.begin(9600);
  Serial.println("SMART LIBRARY NOISE MONITOR");
}

void loop() {

  int highest = 0;
  int lowest = 1023;

  noTone(BUZZER);
  buzzerActive = false;

  delay(20);

  unsigned long start = millis();

  while (millis() - start < 200) {
    int reading = analogRead(SENSOR_PIN);

    if (reading > highest) highest = reading;
    if (reading < lowest) lowest = reading;
  }

  int soundLevel = highest - lowest;

  if (soundLevel >= HIGH_NOISE) {
    loudMode = true;
    quietStart = 0;
  }

  if (loudMode) {
    if (soundLevel <= QUIET_LEVEL) {

      if (quietStart == 0) {
        quietStart = millis();
      }

      if (millis() - quietStart >= QUIET_CONFIRM_TIME) {
        loudMode = false;
        quietStart = 0;
      }

    } else {
      quietStart = 0;
    }
  }

  if (loudMode) {
    digitalWrite(GREEN_LED, LOW);
    digitalWrite(YELLOW_LED, LOW);
    digitalWrite(RED_LED, HIGH);

    if (millis() - lastBeepTime >= LISTEN_INTERVAL) {
      tone(BUZZER, 2000);
      buzzerActive = true;
      beepStart = millis();
      lastBeepTime = millis();
    }

  } else if (soundLevel >= MEDIUM_NOISE) {
    digitalWrite(GREEN_LED, LOW);
    digitalWrite(YELLOW_LED, HIGH);
    digitalWrite(RED_LED, LOW);
    noTone(BUZZER);

  } else {
    digitalWrite(GREEN_LED, HIGH);
    digitalWrite(YELLOW_LED, LOW);
    digitalWrite(RED_LED, LOW);
    noTone(BUZZER);
  }

  if (buzzerActive &&
      millis() - beepStart >= BEEP_DURATION) {
    noTone(BUZZER);
    buzzerActive = false;
  }

  Serial.print("Sound Level: ");
  Serial.print(soundLevel);
  Serial.print(" | Mode: ");

  if (loudMode) {
    Serial.println("LOUD");
  } else if (soundLevel >= MEDIUM_NOISE) {
    Serial.println("MODERATE");
  } else {
    Serial.println("QUIET");
  }

  delay(100);
}
