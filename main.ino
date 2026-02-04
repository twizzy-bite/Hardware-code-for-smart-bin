#include <Servo.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

#define TRIG_PIN 9
#define ECHO_PIN 10
#define IR_PIN 2
#define SERVO_PIN 6
#define BUZZER_PIN 5
#define GREEN_LED 3
#define RED_LED 4

Servo lidServo;
LiquidCrystal_I2C lcd(0x27, 16, 2);

const int BIN_DEPTH = 30;
const int FULL_LEVEL = 90;

void setup() {
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  pinMode(IR_PIN, INPUT);
  pinMode(BUZZER_PIN, OUTPUT);
  pinMode(GREEN_LED, OUTPUT);
  pinMode(RED_LED, OUTPUT);

  lidServo.attach(SERVO_PIN);
  lidServo.write(0);

  lcd.init();
  lcd.backlight();

  lcd.setCursor(0, 0);
  lcd.print("Smart Waste Bin");
  delay(2000);
  lcd.clear();
}

long getDistance() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  long duration = pulseIn(ECHO_PIN, HIGH);
  long distance = duration * 0.034 / 2;
  return distance;
}

void loop() {
  long distance = getDistance();
  int fillPercent = map(distance, BIN_DEPTH, 0, 0, 100);
  fillPercent = constrain(fillPercent, 0, 100);

  lcd.setCursor(0, 0);
  lcd.print("Fill level:     ");
  lcd.setCursor(12, 0);
  lcd.print(fillPercent);
  lcd.print("%");

  if (fillPercent >= FULL_LEVEL) {
    digitalWrite(RED_LED, HIGH);
    digitalWrite(GREEN_LED, LOW);
    digitalWrite(BUZZER_PIN, HIGH);
    lcd.setCursor(0, 1);
    lcd.print("Status: FULL   ");
  } else {
    digitalWrite(RED_LED, LOW);
    digitalWrite(GREEN_LED, HIGH);
    digitalWrite(BUZZER_PIN, LOW);
    lcd.setCursor(0, 1);
    lcd.print("Status: OK     ");
  }

  if (digitalRead(IR_PIN) == HIGH && fillPercent < FULL_LEVEL) {
    lidServo.write(90);
    delay(3000);
    lidServo.write(0);
  }

  delay(500);
}
