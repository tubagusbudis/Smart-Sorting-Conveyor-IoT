#include <LiquidCrystal.h>
#include <Servo.h>

// --- LCD PARALEL: RS, EN, D4, D5, D6, D7 ---
LiquidCrystal lcd(12, 2, 4, 7, A1, A2);

// --- PIN ---
const int pinPIR    = 8;
const int pinTrig   = 13;
const int pinEcho   = 11;
const int pinServo  = 9;
const int pinPot    = A0;
const int ledRed    = 6;
const int ledYellow = 5;
const int ledGreen  = 10;
const int ledBlue   = 3;

Servo sorterServo;
long duration;
int distance;
int threshold;

// =============================================
void setup() {
  Serial.begin(9600);
  Serial.println("Setup started...");

  // Init LCD Paralel
  lcd.begin(16, 2);
  Serial.println("LCD init OK");

  lcd.setCursor(0, 0);
  lcd.print("Conveyor System");
  lcd.setCursor(0, 1);
  lcd.print("Starting...");
  delay(2000);
  lcd.clear();
  Serial.println("LCD ready!");

  // Pin setup
  pinMode(pinPIR,    INPUT);
  pinMode(pinTrig,   OUTPUT);
  pinMode(pinEcho,   INPUT);
  pinMode(ledRed,    OUTPUT);
  pinMode(ledYellow, OUTPUT);
  pinMode(ledGreen,  OUTPUT);
  pinMode(ledBlue,   OUTPUT);

  sorterServo.attach(pinServo);
  sorterServo.write(0);

  Serial.println("Setup complete!");
}

// =============================================
void loop() {
  // Baca threshold dari potentiometer
  threshold = map(analogRead(pinPot), 0, 1023, 5, 50);

  // Baca jarak dari HC-SR04
  digitalWrite(pinTrig, LOW);
  delayMicroseconds(5);
  digitalWrite(pinTrig, HIGH);
  delayMicroseconds(10);
  digitalWrite(pinTrig, LOW);
  duration = pulseIn(pinEcho, HIGH, 30000);
  distance = duration * 0.034 / 2;

  // Baca PIR
  int irStatus = digitalRead(pinPIR);

  // Update LCD
  updateLCD(irStatus);

  // Debug Serial
  Serial.print("Dist: "); Serial.print(distance);
  Serial.print("cm | Threshold: "); Serial.print(threshold);
  Serial.print("cm | PIR: "); Serial.println(irStatus);

  // Logika utama
  if (irStatus == HIGH) {
    emergencyAction();
  }
  else if (distance > 2 && distance < threshold) {
    sortingAction();
  }
  else {
    idleAction();
  }

  delay(200);
}

// =============================================
void updateLCD(int safety) {
  // Baris 1: Jarak & Threshold
  lcd.setCursor(0, 0);
  lcd.print("D:");
  lcd.print(distance);
  lcd.print("cm ");
  lcd.setCursor(8, 0);
  lcd.print("T:");
  lcd.print(threshold);
  lcd.print("cm  ");

  // Baris 2: Status Safety
  lcd.setCursor(0, 1);
  if (safety == HIGH) {
    lcd.print("STATUS: DANGER  ");
  } else {
    lcd.print("STATUS: SAFE    ");
  }
}

// =============================================
void idleAction() {
  sorterServo.write(0);
  digitalWrite(ledRed,    LOW);
  digitalWrite(ledYellow, LOW);
  digitalWrite(ledBlue,   LOW);
  digitalWrite(ledGreen,  HIGH);
}

void sortingAction() {
  sorterServo.write(90);
  for (int i = 0; i < 2; i++) {
    digitalWrite(ledYellow, HIGH); digitalWrite(ledGreen, LOW);  digitalWrite(ledBlue, LOW);  delay(150);
    digitalWrite(ledYellow, LOW);  digitalWrite(ledGreen, HIGH); digitalWrite(ledBlue, LOW);  delay(150);
    digitalWrite(ledYellow, LOW);  digitalWrite(ledGreen, LOW);  digitalWrite(ledBlue, HIGH); delay(150);
  }
  sorterServo.write(0);
  digitalWrite(ledYellow, LOW);
  digitalWrite(ledBlue,   LOW);
}

void emergencyAction() {
  sorterServo.write(0);
  digitalWrite(ledGreen,  LOW);
  digitalWrite(ledYellow, LOW);
  digitalWrite(ledBlue,   LOW);
  digitalWrite(ledRed,    HIGH);
  delay(150);
  digitalWrite(ledRed,    LOW);
  delay(150);
}