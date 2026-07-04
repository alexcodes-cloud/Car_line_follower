#include <NewPing.h>

const int ENA = 3, IN1 = 10, IN2 = 11 , IN3 = 8, IN4 = 9, ENB = 5;

const int IR_PINS[] = {12,A0, A1, A2, A3, 2};
int weights[] = {-50, -15, -5, 5, 15, 50};

const int TRIG_PIN = 7;
const int ECHO_PIN = 6;
const int MAX_DISTANCE = 50;
NewPing sonar(TRIG_PIN, ECHO_PIN, MAX_DISTANCE);
long distance = 0;
long duration = 0;

const int ldr = A4;
int status = 0;

float error = 0;
float lastError = 0;
float weightedSum = 0;
int activeIR = 0;

float P = 0;
float Kp = 3.5; 
float Kd = 10; 
float D = 0;
float pdOutput = 0;

int baseSpeed = 130;
int leftSpeed = 0;
int rightSpeed = 0;

bool isIntersection = false;
bool stop = false;
int stopCount = 0;
unsigned long lostLineTime = 0; 
bool isTiming = false;
int stopUltra = 0;

void setup() {
  for(int i=0; i<6; i++) 
    pinMode(IR_PINS[i], INPUT);
  pinMode(ENA, OUTPUT); 
  pinMode(IN1, OUTPUT); 
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT); 
  pinMode(IN4, OUTPUT);
  pinMode(ENB, OUTPUT); 
  pinMode(ldr, INPUT);
  Serial.begin(9600);
  
  status = analogRead(ldr);
  while(status >= 50) {
    setMotors(0,0);
    status = analogRead(ldr);
  }
}

void loop() {
  distance = sonar.ping_cm();
  if (distance == 0) distance = 999;
  error = getError();

  if (activeIR == 6 || activeIR == 5) {
    setMotors(baseSpeed, baseSpeed);
    delay(900);
    setMotors(0, 0);
    delay(5000); 
    setMotors(-baseSpeed, baseSpeed); 
    delay(500); 
    setMotors(0, 0); 
    while(true){} 
  }
  else if (activeIR != 0) {
    P = Kp * error;
    D = Kd * (error - lastError);
    pdOutput = P + D;
    leftSpeed = baseSpeed + pdOutput;
    rightSpeed = baseSpeed - pdOutput;
    setMotors(leftSpeed, rightSpeed);
    lastError = error;
  }
  else {
    if (distance < 20 && stopUltra == 0) {
        stopUltra = 1;
        setMotors(baseSpeed, baseSpeed);
        
      while (activeIR == 0) {
        distance = sonar.ping_cm();
        if (distance == 0) distance = 999;
        
        if(distance <= 9 && distance >= 6) {
          setMotors(baseSpeed, baseSpeed);
        }
        else if (distance > 9 && distance < 40) {
          setMotors(baseSpeed, baseSpeed - 70); 
        }
        else if (distance < 6) {
          setMotors(baseSpeed - 70, baseSpeed);
        }
        else if (distance >= 40) {
          setMotors(baseSpeed, 30); 
        }
      
        error = getError(); 
      }
    } else {
      if (lastError >= -15 && lastError <= 15) 
        setMotors(baseSpeed, baseSpeed); 
      else if (lastError < -15) 
        setMotors(-60, baseSpeed); 
      else 
        setMotors(baseSpeed, -60); 
    }
  }
}

float getError() {
  weightedSum = 0;
  activeIR = 0;
  isIntersection = false;
  for(int i = 0; i < 6; i++) {
    if(digitalRead(IR_PINS[i]) == HIGH) { 
      weightedSum += weights[i];
      activeIR++;
    }
  }
  if (activeIR >= 4)
    isIntersection = true;
  if (activeIR == 6){
    stop = true;
    stopCount++;
  }
  if(activeIR != 0) 
    return weightedSum / activeIR;
  return lastError;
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
  analogWrite(ENA, constrain(leftSpeed, 0, 255));

  if (rightSpeed >= 0) {
    digitalWrite(IN3, HIGH);
    digitalWrite(IN4, LOW);
  } else {
    digitalWrite(IN3, LOW);
    digitalWrite(IN4, HIGH);
    rightSpeed = -rightSpeed;
  }
  analogWrite(ENB, constrain(rightSpeed, 0, 255));
}