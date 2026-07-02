// --- PINS ---
const int ENA = 5, IN1 = 8, IN2 = 9, IN3 = 10, IN4 = 11, ENB = 3;

//IR
const int IR_PINS[] = {12,A0, A1, A2, A3, 2};
int weights[] = {-30, -20, -10, 10, 20, 30}; 

// ultrasonic
const int TRIG_PIN = 7;
const int ECHO_PIN = 6;	
long distance = 0;
long duration = 0;

//error	
float error = 0;
float lastError = 0;
float weightedSum = 0;
int activeIR = 0;

//p
float P = 0;
float Kp = 3.5; 

//D
float Kd = 6; // kd >>> kp
float D = 0;
float pdOutput = 0;

//speed
int baseSpeed = 100;
int leftSpeed = 0;
int rightSpeed = 0;

bool isIntersection = false;
bool stop = false;
int stopCount = 0;
unsigned long lostLineTime = 0; 
bool isTiming = false;


void setup() {
	for(int i=0; i<6; i++) 
		pinMode(IR_PINS[i], INPUT);
	pinMode(ENA, OUTPUT); 
	pinMode(IN1, OUTPUT); 
	pinMode(IN2, OUTPUT);
	pinMode(IN3, OUTPUT); 
	pinMode(IN4, OUTPUT);
	pinMode(ENB, OUTPUT); 
	pinMode(TRIG_PIN, OUTPUT);
	pinMode(ECHO_PIN, INPUT);
	Serial.begin(9600);
}


void loop() 
{
  error = getError(); 

	if (isIntersection) {
		// while (stop)
		// 	setMotors(0, 0);
		setMotors(-60, baseSpeed + 60);
    delay(200); 
		isTiming = false;
  }
  else if (activeIR != 0) 
	{
		isTiming = false;
    P = Kp * error;
    D = Kd * (error - lastError); 
    pdOutput = P + D;
    
    leftSpeed = baseSpeed + pdOutput;
    rightSpeed = baseSpeed - pdOutput;
    setMotors(leftSpeed, rightSpeed);
    
    lastError = error; 
  }
  else 
	{
    distance = getDistance(); 
    
    if (distance < 30) 
		{
			isTiming = false;
      setMotors(baseSpeed - 10 * (distance - 8), baseSpeed + 10 * (distance - 8));
		}
		else 
		{ 
			if (isTiming == false) {
        lostLineTime = millis();
        isTiming = true;
      }
      if (millis() - lostLineTime > 1500) {
        setMotors(0, 0); 
        while (true) {}
      }
    	if (lastError >= -15 && lastError <= 15) 
      	setMotors(baseSpeed, baseSpeed); 
    	else if (lastError < -15) 
      	setMotors(0, baseSpeed); 
    	else 
      	setMotors(baseSpeed, 0); 
    }
  }
}

float getError() 
{
	weightedSum = 0;
	activeIR = 0;
	isIntersection = false;
	for(int i = 0; i < 6; i++) 
	{
		if(digitalRead(IR_PINS[i]) == HIGH) 
		{ 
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

int getDistance() 
{
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);
  
  duration = pulseIn(ECHO_PIN, HIGH, 3000); 
  
  if (duration == 0) 
  	return 999;
  
  return duration * 0.034 / 2;
}