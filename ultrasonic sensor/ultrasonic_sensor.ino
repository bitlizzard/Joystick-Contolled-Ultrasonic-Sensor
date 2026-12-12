#include <Servo.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

Servo radarServo;

// Most I2C LCDs use address 0x27.
LiquidCrystal_I2C lcd(0x27, 16, 2);

const int joystickX = A0;
const int joystickY = A1;
const int joystickButton = 2;
const int servoPin = 9;
const int trigPin = 10;
const int echoPin = 11;
const int greenLED = 6;
const int redLED = 7;

int servoAngle = 90;
const int minAngle = 15;
const int maxAngle = 165;
const int joystickCenter = 512;
const int deadZone = 100;
const int servoStep = 2;
const int detectionDistance = 50;

unsigned long lastMeasurement = 0;
const unsigned long measurementInterval = 500;

void setup() {
  Serial.begin(9600);

  pinMode(joystickButton, INPUT_PULLUP);
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
  pinMode(greenLED, OUTPUT);
  pinMode(redLED, OUTPUT);

  radarServo.attach(servoPin);
  radarServo.write(servoAngle);

  lcd.init();
  lcd.backlight();
  lcd.setCursor(0, 0);
  lcd.print("RADAR SYSTEM");
  lcd.setCursor(0, 1);
  lcd.print("Starting...");
  delay(2000);
  lcd.clear();

  Serial.println("============================");
  Serial.println("      RADAR SYSTEM");
  Serial.println("============================");
  Serial.println("Joystick controls servo");
  Serial.println("Red = Object");
  Serial.println("Green = Clear");
  Serial.println();
}

int getDistance() {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  long duration = pulseIn(echoPin, HIGH, 30000);

  if (duration == 0) {
    return 400;  // No echo: nothing in range
  }

  int distance = duration * 0.0343 / 2;
  return distance;
}

void updateServo() {
  int joystickValue = analogRead(joystickX);

  if (joystickValue < joystickCenter - deadZone) {
    servoAngle -= servoStep;
  } else if (joystickValue > joystickCenter + deadZone) {
    servoAngle += servoStep;
  }

  servoAngle = constrain(servoAngle, minAngle, maxAngle);
  radarServo.write(servoAngle);
}

void updateLEDs(int distance) {
  if (distance <= detectionDistance) {
    digitalWrite(redLED, HIGH);
    digitalWrite(greenLED, LOW);
  } else {
    digitalWrite(redLED, LOW);
    digitalWrite(greenLED, HIGH);
  }
}

void updateDisplay(int distance) {
  lcd.clear();

  lcd.setCursor(0, 0);
  if (distance <= detectionDistance) {
    lcd.print("OBJECT DETECTED");
  } else {
    lcd.print("CLEAR");
  }

  lcd.setCursor(0, 1);
  lcd.print("A:");
  lcd.print(servoAngle);
  lcd.print((char)223);  // Degree symbol
  lcd.print(" D:");

  if (distance >= 400) {
    lcd.print("---");
  } else {
    lcd.print(distance);
    lcd.print("cm");
  }
}

void printSerial(int distance) {
  Serial.print("Angle: ");
  Serial.print(servoAngle);
  Serial.print(" deg | ");

  Serial.print("Distance: ");
  if (distance >= 400) {
    Serial.print("---");
  } else {
    Serial.print(distance);
    Serial.print(" cm");
  }

  Serial.print(" | Status: ");
  if (distance <= detectionDistance) {
    Serial.println("OBJECT DETECTED");
  } else {
    Serial.println("CLEAR");
  }
}

void loop() {
  updateServo();

  if (millis() - lastMeasurement >= measurementInterval) {
    lastMeasurement = millis();

    int distance = getDistance();
    updateLEDs(distance);
    updateDisplay(distance);
    printSerial(distance);
  }

  delay(20);
}
