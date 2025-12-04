#include <Arduino.h>

// Shared standby
#define PIN_STBY  4

// Driver 1 (Front motors)
#define PWMA1  25   // Motor 1 — Front Left (FL)
#define AIN1_1 26
#define AIN2_1 27

#define PWMB1  14   // Motor 2 — Front Right (FR)
#define BIN1_1 16
#define BIN2_1 17

// Driver 2 (Rear motors)
#define PWMB2  13   // Motor 3 — Rear Right (RR)
#define BIN1_2 5
#define BIN2_2 18

#define PWMA2  32   // Motor 4 — Rear Left (RL)
#define AIN1_2 33
#define AIN2_2 19

// Motor directions: all set "forward"
// If any spin wrong, swap AIN1/AIN2 HIGH/LOW or swap motor leads.
void setDir(bool forward, int IN1, int IN2) {
  digitalWrite(IN1, forward ? HIGH : LOW);
  digitalWrite(IN2, forward ? LOW  : HIGH);
}

void setMotor(int PW, int IN1, int IN2, int duty, bool forward=true) {
  if (duty <= 0) {
    // coast
    digitalWrite(IN1, LOW);
    digitalWrite(IN2, LOW);
    analogWrite(PW, 0);
  } else {
    setDir(forward, IN1, IN2);
    analogWrite(PW, duty);
  }
}

// Apply four motor powers at once
void applyMotors(int m1, int m2, int m3, int m4) {
  setMotor(PWMA1, AIN1_1, AIN2_1, m1);
  setMotor(PWMB1, BIN1_1, BIN2_1, m2);
  setMotor(PWMB2, BIN1_2, BIN2_2, m3);
  setMotor(PWMA2, AIN1_2, AIN2_2, m4);
}

void setup() {
  Serial.begin(115200);

  pinMode(PIN_STBY, OUTPUT);
  digitalWrite(PIN_STBY, HIGH);

  int pins[] = {
    PWMA1, AIN1_1, AIN2_1,
    PWMB1, BIN1_1, BIN2_1,
    PWMB2, BIN1_2, BIN2_2,
    PWMA2, AIN1_2, AIN2_2
  };
  for (int p : pins) pinMode(p, OUTPUT);

  Serial.println("Quad movement demo starting...");
}

void loop() {
  const int BASE = 205;      // ~80% power (max 255)
  const int OFFSET = 40;     // how strongly to pitch/roll
  const int ms = 1500;       // time for each direction

  // =========================
  // 1. HOVER (80% throttle)
  // =========================
  Serial.println("Hover...");
  applyMotors(BASE, BASE, BASE, BASE);
  delay(ms);

  // =========================
  // 2. FORWARD
  //   Pitch forward = increase rear motors,
  //                    decrease front motors
  // =========================
  Serial.println("Forward...");
  applyMotors(BASE - OFFSET,  // FL
              BASE - OFFSET,  // FR
              BASE + OFFSET,  // RR
              BASE + OFFSET); // RL
  delay(ms);

  // =========================
  // 3. BACKWARD
  //   Increase front motors, decrease rear
  // =========================
  Serial.println("Backward...");
  applyMotors(BASE + OFFSET, 
              BASE + OFFSET, 
              BASE - OFFSET,
              BASE - OFFSET);
  delay(ms);

  // =========================
  // 4. LEFT
  //   Roll left = increase right motors,
  //               decrease left motors
  // =========================
  Serial.println("Left...");
  applyMotors(BASE - OFFSET, // FL
              BASE + OFFSET, // FR
              BASE + OFFSET, // RR
              BASE - OFFSET);// RL
  delay(ms);

  // =========================
  // 5. RIGHT
  //   Roll right = increase left motors,
  //                decrease right motors
  // =========================
  Serial.println("Right...");
  applyMotors(BASE + OFFSET, // FL
              BASE - OFFSET, // FR
              BASE - OFFSET, // RR
              BASE + OFFSET);// RL
  delay(ms);

  // =========================
  // 6. Stop
  // =========================
  Serial.println("Stop.");
  applyMotors(0,0,0,0);
  delay(2000);
}
