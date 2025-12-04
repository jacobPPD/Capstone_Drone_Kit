#include <Arduino.h>

// One-motor test on TB6612FNG channel A
#define PIN_STBY  4
#define PWMA      25
#define AIN1      26
#define AIN2      27

void setup() {
  Serial.begin(115200);
  pinMode(PIN_STBY, OUTPUT);
  pinMode(AIN1, OUTPUT);
  pinMode(AIN2, OUTPUT);
  pinMode(PWMA, OUTPUT);

  digitalWrite(PIN_STBY, HIGH);   // enable driver
  digitalWrite(AIN1, HIGH);       // forward (swap HIGH/LOW to reverse)
  digitalWrite(AIN2, LOW);

  Serial.println("Starting motor ramp (analogWrite)...");
}

void loop() {
  // ramp up
  for (int d = 0; d <= 120; d += 5) {
    analogWrite(PWMA, d);   // 0..255 duty
    delay(150);
  }
  // hold
  analogWrite(PWMA, 120);
  delay(1500);
  // ramp down
  for (int d = 120; d >= 0; d -= 10) {
    analogWrite(PWMA, d);
    delay(80);
  }
  analogWrite(PWMA, 0);
  delay(1500);
}
