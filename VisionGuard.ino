#include <Wire.h> 
#include <LiquidCrystal_I2C.h>

// I2C Address 0x27
LiquidCrystal_I2C lcd(0x27, 16, 2);  

const int trigPin = 9;
const int echoPin = 10;
const int buzzerPin = 8;
const int alertDistance = 50; 

void setup() {
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
  pinMode(buzzerPin, OUTPUT);
  
  lcd.init();      // IF ERROR HERE: Change to lcd.begin();
  lcd.backlight();
  
  lcd.setCursor(0, 0); 
  lcd.print("Eye Protection");
  delay(2000);
  lcd.clear();
}

void loop() {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);
  
  long duration = pulseIn(echoPin, HIGH);
  int distance = duration * 0.034 / 2;
  
  lcd.setCursor(0, 0); 
  lcd.print("Dist: ");
  lcd.print(distance);
  lcd.print(" cm    ");
  
  if (distance > 0 && distance < alertDistance) {
    lcd.setCursor(0, 1);
    lcd.print("! TOO CLOSE !");
    tone(buzzerPin, 1000); 
    delay(200); 
    noTone(buzzerPin);
  } else {
    lcd.setCursor(0, 1);
    lcd.print("   Safe Dist   ");
    noTone(buzzerPin);
  }
  delay(100);
}
