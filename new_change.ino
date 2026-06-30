// motor driver
const int ENA = 5;
const int IN1 = 8;
const int IN2 = 9;
const int IN3 = 10;
const int IN4 = 11;
const int ENB = 3;
// IR 
const int IR_L = A0;
const int IR_C = A1;
const int IR_R = A2;
const int IR_control = A3;
// LDR 
const int LDR = A4;
// base speeds motors
int BASE_SPEED_LEFT = 150; 
int BASE_SPEED_RIGHT = 200;
// Ultrasonic 
const int trigPin = 7;
const int echoPin = 6;

void setup() 
{
  pinMode(ENA, OUTPUT); 
  pinMode(IN1, OUTPUT); 
  pinMode(IN2, OUTPUT);
  pinMode(ENB, OUTPUT); 
  pinMode(IN3, OUTPUT); 
  pinMode(IN4, OUTPUT);
  pinMode(IR_L, INPUT); 
  pinMode(IR_C, INPUT); 
  pinMode(IR_R, INPUT);
  pinMode(IR_control, INPUT);
}

// -1 = line lost to the left, 1 = lost to the right, 0 = unknown
int lastDirection = 0;

void loop() {
  int left = digitalRead(IR_L);
  int center = digitalRead(IR_C);
  int right = digitalRead(IR_R);
  int control = digitalRead(IR_control);
  int status = analogRead(LDR);

  while (status >= 50) {
    setMotors(0, 0);
    status = analogRead(LDR);
  }

  if (left == LOW && center == HIGH && right == LOW) {
    setMotors(BASE_SPEED_LEFT, BASE_SPEED_RIGHT);
    lastDirection = 0;
  }
  else if (center == HIGH && right == HIGH && left == LOW) {
    setMotors(BASE_SPEED_LEFT, BASE_SPEED_RIGHT / 4);
    lastDirection = 1;
  }
  else if (center == LOW && right == HIGH && left == LOW) {
    setMotors(BASE_SPEED_LEFT, -BASE_SPEED_RIGHT / 2);
    lastDirection = 1;
  }
  else if (center == HIGH && left == HIGH && right == LOW) {
    setMotors(BASE_SPEED_LEFT / 4, BASE_SPEED_RIGHT);
    lastDirection = -1;
  }
  else if (center == LOW && left == HIGH && right == LOW) {
    setMotors(-BASE_SPEED_LEFT / 2, BASE_SPEED_RIGHT);
    lastDirection = -1;
  }
  else if (left == HIGH && center == HIGH && right == HIGH) {
    setMotors(BASE_SPEED_LEFT, BASE_SPEED_RIGHT);
  }
  else if (left == LOW && center == LOW && right == LOW) {
    if (lastDirection == 1) {
      setMotors(BASE_SPEED_LEFT / 2, -BASE_SPEED_RIGHT / 2);
    } else if (lastDirection == -1) {
      setMotors(-BASE_SPEED_LEFT / 2, BASE_SPEED_RIGHT / 2);
    } else {
      setMotors(0, 0);
    }
  }
}

void setMotors(int leftSpeed, int rightSpeed) {
  if (leftSpeed >= 0) {
    digitalWrite(IN1, HIGH);
    digitalWrite(IN2, LOW);
  } else {
    digitalWrite(IN1, LOW);
    digitalWrite(IN2, HIGH);
    leftSpeed = -leftSpeed;
  }
  analogWrite(ENA, leftSpeed);

  if (rightSpeed >= 0) {
    digitalWrite(IN3, HIGH);
    digitalWrite(IN4, LOW);
  } else {
    digitalWrite(IN3, LOW);
    digitalWrite(IN4, HIGH);
    rightSpeed = -rightSpeed;
  }
  analogWrite(ENB, rightSpeed);
}
