#include <Servo.h>

// =================================
// MOTOR DRIVER CONNECTIONS
// =================================

#define ENA 5
#define IN1 7
#define IN2 8

#define ENB 6
#define IN3 9
#define IN4 10

// =================================
// ULTRASONIC SENSOR
// =================================

#define TRIG A0
#define ECHO A1

// =================================
// SERVO
// =================================

#define SERVO_PIN 3

Servo scanner;

// =================================
// SETTINGS
// =================================

int motorSpeed = 150;

int safeDistance = 20;

int centerAngle = 90;
int leftAngle = 150;
int rightAngle = 30;

int leftDistance;
int rightDistance;

// =================================
// SETUP
// =================================

void setup() {

  Serial.begin(9600);

  pinMode(ENA, OUTPUT);
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);

  pinMode(ENB, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);

  pinMode(TRIG, OUTPUT);
  pinMode(ECHO, INPUT);

  scanner.attach(SERVO_PIN);

  scanner.write(centerAngle);

  stopCar();

  delay(1000);

  Serial.println("ROBOT READY");

}

// =================================
// DISTANCE MEASUREMENT
// =================================

int getDistance() {

  digitalWrite(TRIG, LOW);
  delayMicroseconds(2);

  digitalWrite(TRIG, HIGH);
  delayMicroseconds(10);

  digitalWrite(TRIG, LOW);

  long duration = pulseIn(ECHO, HIGH, 25000);

  if (duration == 0) {
    return 400;
  }

  return duration * 0.034 / 2;

}

// =================================
// FORWARD
// =================================

void forward() {

  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);

  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);

  analogWrite(ENA, motorSpeed);
  analogWrite(ENB, motorSpeed);

}

// =================================
// BACKWARD
// =================================

void backward() {

  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);

  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);

  analogWrite(ENA, motorSpeed);
  analogWrite(ENB, motorSpeed);

}

// =================================
// STOP
// =================================

void stopCar() {

  analogWrite(ENA, 0);
  analogWrite(ENB, 0);

  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);

  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);

}

// =================================
// TURN LEFT
// =================================

void turnLeft() {

  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);

  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);

  analogWrite(ENA, motorSpeed);
  analogWrite(ENB, motorSpeed);

}

// =================================
// TURN RIGHT
// =================================

void turnRight() {

  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);

  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);

  analogWrite(ENA, motorSpeed);
  analogWrite(ENB, motorSpeed);

}

// =================================
// SLOW SERVO SCANNING
// =================================

void servoSlow(int target) {

  int current = scanner.read();

  if (target > current) {

    for (int angle = current; angle <= target; angle++) {

      scanner.write(angle);
      delay(20);

    }

  }

  else {

    for (int angle = current; angle >= target; angle--) {

      scanner.write(angle);
      delay(20);

    }

  }

  delay(300);

}

// =================================
// OBSTACLE AVOIDANCE
// =================================

void avoidObstacle() {

  stopCar();

  delay(300);

  // Reverse

  backward();

  delay(250);

  stopCar();

  delay(300);

  // Scan LEFT

  servoSlow(leftAngle);

  leftDistance = getDistance();

  Serial.print("LEFT: ");
  Serial.println(leftDistance);

  // Scan RIGHT

  servoSlow(rightAngle);

  rightDistance = getDistance();

  Serial.print("RIGHT: ");
  Serial.println(rightDistance);

  // Return CENTER

  servoSlow(centerAngle);

  delay(200);

  // Choose direction

  if (leftDistance > rightDistance) {

    Serial.println("TURN LEFT");

    turnLeft();

    delay(500);

  }

  else {

    Serial.println("TURN RIGHT");

    turnRight();

    delay(500);

  }

  stopCar();

  delay(200);

}

// =================================
// MAIN LOOP
// =================================

void loop() {

  scanner.write(centerAngle);

  int distance = getDistance();

  Serial.print("FRONT DISTANCE: ");
  Serial.println(distance);

  if (distance > safeDistance) {

    forward();

  }

  else {

    Serial.println("OBSTACLE DETECTED");

    avoidObstacle();

  }

  delay(50);

}