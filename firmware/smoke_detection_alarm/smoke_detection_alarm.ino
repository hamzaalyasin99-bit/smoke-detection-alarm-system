#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <stdio.h>

// Educational raw-ADC demonstration, not a certified gas/smoke/CO alarm.
constexpr uint8_t MQ2_PIN = A0;
constexpr uint8_t MQ7_PIN = A1;
constexpr uint8_t GREEN_LED_PIN = 8;
constexpr uint8_t RED_LED_PIN = 12;
constexpr uint8_t BUZZER_PIN = 6;

constexpr unsigned GAS_THRESHOLD = 400; // Raw 10-bit ADC counts, not ppm.
constexpr unsigned long UPDATE_INTERVAL_MS = 300;
constexpr unsigned long STARTUP_MESSAGE_MS = 2000;
constexpr unsigned BUZZER_FREQUENCY_HZ = 1500;
// Original design uses tone() for a passive buzzer. Set true only for a
// verified active-high DC buzzer/driver; check its current requirements.
constexpr bool ACTIVE_BUZZER = false;

LiquidCrystal_I2C lcd(0x27, 16, 2);
unsigned long lastUpdateTime = 0;

void setup() {
  Serial.begin(9600);
  pinMode(MQ2_PIN, INPUT);
  pinMode(MQ7_PIN, INPUT);
  pinMode(GREEN_LED_PIN, OUTPUT);
  pinMode(RED_LED_PIN, OUTPUT);
  pinMode(BUZZER_PIN, OUTPUT);
  digitalWrite(GREEN_LED_PIN, LOW);
  digitalWrite(RED_LED_PIN, LOW);
  digitalWrite(BUZZER_PIN, LOW);

  lcd.init();
  lcd.backlight();
  lcd.setCursor(0, 0);
  lcd.print("MQ2 & MQ7 System");
  lcd.setCursor(0, 1);
  lcd.print("Demo startup... ");
  // UI delay only; follow the sensor manufacturer's stabilization guidance.
  delay(STARTUP_MESSAGE_MS);
  lastUpdateTime = millis() - UPDATE_INTERVAL_MS;
}

void loop() {
  const unsigned long now = millis();
  if (now - lastUpdateTime < UPDATE_INTERVAL_MS) {
    return;
  }
  lastUpdateTime = now;

  const unsigned mq2Value = analogRead(MQ2_PIN);
  const unsigned mq7Value = analogRead(MQ7_PIN);
  const bool alarm = mq2Value >= GAS_THRESHOLD || mq7Value >= GAS_THRESHOLD;

  Serial.print("MQ2 (A0): ");
  Serial.print(mq2Value);
  Serial.print(" | MQ7 (A1): ");
  Serial.println(mq7Value);

  // Exactly 16 characters, including for two four-digit ADC readings.
  char row[17];
  snprintf(row, sizeof(row), "M2:%4u M7:%4u ", mq2Value, mq7Value);
  lcd.setCursor(0, 0);
  lcd.print(row);

  digitalWrite(GREEN_LED_PIN, alarm ? LOW : HIGH);
  digitalWrite(RED_LED_PIN, alarm ? HIGH : LOW);

  if (ACTIVE_BUZZER) {
    digitalWrite(BUZZER_PIN, alarm ? HIGH : LOW);
  } else if (alarm) {
    tone(BUZZER_PIN, BUZZER_FREQUENCY_HZ);
  } else {
    noTone(BUZZER_PIN);
    digitalWrite(BUZZER_PIN, LOW);
  }

  lcd.setCursor(0, 1);
  lcd.print(alarm ? "ALERT: GAS HIGH!" : "STATUS: NORMAL  ");
}
