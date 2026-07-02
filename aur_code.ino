#include <Wire.h>
#include <LiquidCrystal_I2C.h>

// LCD setup
LiquidCrystal_I2C lcd(0x27, 16, 2); // Change to 0x3F if needed

// Button pins
#define v1 3
#define v2 4
#define v3 5
#define v4 6
#define v5 7

// LED pins
#define GREEN_LED 12
#define RED_LED 13

// Vote counters
int vote1 = 0, vote2 = 0, vote3 = 0, vote4 = 0;

void setup() {
  // Buttons
  pinMode(v1, INPUT_PULLUP);
  pinMode(v2, INPUT_PULLUP);
  pinMode(v3, INPUT_PULLUP);
  pinMode(v4, INPUT_PULLUP);
  pinMode(v5, INPUT_PULLUP);

  // LEDs
  pinMode(GREEN_LED, OUTPUT);
  pinMode(RED_LED, OUTPUT);

  // LCD
  lcd.begin(16, 2);
  lcd.backlight();

  lcd.clear();
  lcd.setCursor(0,0);
  lcd.print("Digital Voting");
  lcd.setCursor(0,1);
  lcd.print("Machine");
  delay(2000);

  lcd.clear();
}

void loop() {
  // Display votes
  lcd.setCursor(0,0);
  lcd.print("A:");
  lcd.print(vote1);

  lcd.setCursor(6,0);
  lcd.print("B:");
  lcd.print(vote2);

  lcd.setCursor(0,1);
  lcd.print("C:");
  lcd.print(vote3);

  lcd.setCursor(6,1);
  lcd.print("D:");
  lcd.print(vote4);

  // Voting buttons → Green LED
  if(digitalRead(v1) == LOW) { vote1++; digitalWrite(GREEN_LED,HIGH); delay(500); digitalWrite(GREEN_LED,LOW); }
  if(digitalRead(v2) == LOW) { vote2++; digitalWrite(GREEN_LED,HIGH); delay(500); digitalWrite(GREEN_LED,LOW); }
  if(digitalRead(v3) == LOW) { vote3++; digitalWrite(GREEN_LED,HIGH); delay(500); digitalWrite(GREEN_LED,LOW); }
  if(digitalRead(v4) == LOW) { vote4++; digitalWrite(GREEN_LED,HIGH); delay(500); digitalWrite(GREEN_LED,LOW); }

  // Result button → Red LED
  if(digitalRead(v5) == LOW) {
    digitalWrite(RED_LED,HIGH);
    lcd.clear();
    int total = vote1 + vote2 + vote3 + vote4;

    if(total == 0) lcd.print("No Vote");
    else if(vote1>vote2 && vote1>vote3 && vote1>vote4) lcd.print("A Wins");
    else if(vote2>vote1 && vote2>vote3 && vote2>vote4) lcd.print("B Wins");
    else if(vote3>vote1 && vote3>vote2 && vote3>vote4) lcd.print("C Wins");
    else if(vote4>vote1 && vote4>vote2 && vote4>vote3) lcd.print("D Wins");
    else lcd.print("Vote Tied");

    delay(3000); // keep result and red LED visible
    digitalWrite(RED_LED,LOW);

    // Reset votes
    vote1 = vote2 = vote3 = vote4 = 0;
    lcd.clear();
  }
}
