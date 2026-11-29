#include <Servo.h>

// LDR Sensors
#define LDR_TL A0
#define LDR_TR A1
#define LDR_BL A2
#define LDR_BR A3

// L298N Horizontal Motor
#define ENA 5
#define IN1 6
#define IN2 7

// Servos
#define SERVO1_PIN 9
#define SERVO2_PIN 10

Servo servo1, servo2;

int tiltAngle = 90;

const int DEAD_BAND = 35;
const int MOTOR_SPEED = 100;
const int STEP = 1;

void stopHorizontal() {
  analogWrite(ENA, 0);
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
}

void moveLeft() {
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  analogWrite(ENA, MOTOR_SPEED);
}

void moveRight() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  analogWrite(ENA, MOTOR_SPEED);
}

void setTilt(int angle) {
  angle = constrain(angle, 30, 150);
  tiltAngle = angle;

  servo1.write(tiltAngle);
  servo2.write(180 - tiltAngle);
}

void setup() {
  Serial.begin(9600);

  pinMode(ENA, OUTPUT);
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);

  servo1.attach(SERVO1_PIN);
  servo2.attach(SERVO2_PIN);

  stopHorizontal();
  setTilt(90);

  delay(1000);
}

void loop() {
  int tl = analogRead(LDR_TL);
  int tr = analogRead(LDR_TR);
  int bl = analogRead(LDR_BL);
  int br = analogRead(LDR_BR);

  int left = (tl + bl) / 2;
  int right = (tr + br) / 2;

  int top = (tl + tr) / 2;
  int bottom = (bl + br) / 2;

  Serial.print("TL:"); Serial.print(tl);
  Serial.print(" TR:"); Serial.print(tr);
  Serial.print(" BL:"); Serial.print(bl);
  Serial.print(" BR:"); Serial.println(br);

  // Horizontal tracking
  int horizontalDiff = left - right;

  if (abs(horizontalDiff) > DEAD_BAND) {
    if (horizontalDiff > 0)
      moveLeft();
    else
      moveRight();
  } else {
    stopHorizontal();
  }

  // Vertical tracking
  int verticalDiff = top - bottom;

  if (abs(verticalDiff) > DEAD_BAND) {
    if (verticalDiff > 0)
      setTilt(tiltAngle - STEP);
    else
      setTilt(tiltAngle + STEP);
  }

  delay(100);
}
