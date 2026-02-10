#include <Servo.h>

Servo scanner;

// ---------------- PINS ----------------
#define SERVO_PIN 9
#define TRIG_PIN 7
#define ECHO_PIN 6
#define FLAME_PIN A0
#define RELAY_PIN 13

#define M1 2
#define M2 3
#define M3 4
#define M4 5

#define FLAME_THRESHOLD 500

// --------------------------------------
long duration;
int distance;
int flameValue;

int angle = 30;
int direction = 1;   // servo sweep direction
bool fireLocked = false;

// --------------------------------------
void setup() {
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  pinMode(FLAME_PIN, INPUT);

  pinMode(RELAY_PIN, OUTPUT);
  // Setting to HIGH at start because most relays are OFF when HIGH
  digitalWrite(RELAY_PIN, HIGH); 

  pinMode(M1, OUTPUT);
  pinMode(M2, OUTPUT);
  pinMode(M3, OUTPUT);
  pinMode(M4, OUTPUT);

  stopRobot();

  scanner.attach(SERVO_PIN);
  scanner.write(90);

  Serial.begin(9600);
}

// --------------------------------------
void loop() {
  flameValue = analogRead(FLAME_PIN);
  distance = getDistance();

  Serial.print("Flame: ");
  Serial.print(flameValue);
  Serial.print("  Distance: ");
  Serial.println(distance);

  // ---------------- NO FIRE ----------------
  if (flameValue > FLAME_THRESHOLD && fireLocked == false) {
    digitalWrite(RELAY_PIN, HIGH);   // Pump OFF
    scanServo();                     // keep scanning
    moveForward();                   // keep moving
  }
  // ---------------- FIRE DETECTED ----------------
  else {
    fireLocked = true;
    stopRobot();            
    
    approachFire();

    if (distance <= 20 && distance > 0) {
      extinguishFire();
      fireLocked = false;
    }
  }
  delay(60);
}

void scanServo() {
  angle += direction * 3;
  if (angle >= 150) direction = -1;
  if (angle <= 30) direction = 1;
  scanner.write(angle);
}

void approachFire() {
  if (angle > 110) {
    turnLeft();
  }
  else if (angle < 70) {
    turnRight();
  }
  else {
    moveForward();
  }
  delay(100); // Give motors time to move
}

int getDistance() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);
  duration = pulseIn(ECHO_PIN, HIGH, 30000);
  return duration * 0.034 / 2;
}

// ---------------- MOTOR CONTROL (DIRECTIONS FLIPPED) ----------------

void moveForward() {
  // Swapped HIGH/LOW for all pins to fix backward movement
  digitalWrite(M1, LOW);
  digitalWrite(M2, HIGH);
  digitalWrite(M3, HIGH);
  digitalWrite(M4, LOW);
}

void turnLeft() {
  digitalWrite(M1, HIGH);
  digitalWrite(M2, LOW);
  digitalWrite(M3, HIGH);
  digitalWrite(M4, LOW);
}

void turnRight() {
  digitalWrite(M1, LOW);
  digitalWrite(M2, HIGH);
  digitalWrite(M3, LOW);
  digitalWrite(M4, HIGH);
}

void stopRobot() {
  digitalWrite(M1, LOW);
  digitalWrite(M2, LOW);
  digitalWrite(M3, LOW);
  digitalWrite(M4, LOW);
}

// --------------------------------------
void extinguishFire() {
  stopRobot();
  digitalWrite(RELAY_PIN, LOW);   // Pump ON (Active Low)

  for (int i = 0; i < 3; i++) {
    for (int a = 70; a <= 110; a += 5) {
      scanner.write(a);
      delay(50);
    }
    for (int a = 110; a >= 70; a -= 5) {
      scanner.write(a);
      delay(50);
    }
  }

  digitalWrite(RELAY_PIN, HIGH);  // Pump OFF
  scanner.write(90);
}