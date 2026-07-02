// --- PINS ---
const int ENA = 5, IN1 = 8, IN2 = 9, IN3 = 10, IN4 = 11, ENB = 3;

//IR
const int IR_PINS[] = {12,A0, A1, A2, A3, 2};
int weights[] = {-3, -2, -1, 1, 2, 3}; 

// ultrasonic
const int TRIG_PIN = 7;
const int ECHO_PIN = 6;	

//speed
int baseSpeed = 100;
int fastSpeed = 150;
int slowSpeed = 50;

int duration = 0;

int status = 0;

// int cases[64][2];
enum mode {lift, right, forword}
struct cases{
	int lift;
	int ritgh;
	mode fun;
}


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


	for (int i = 0; i < 64; i++)
	{
		cases[i][0] = baseSpeed;
		cases[i][1] = baseSpeed;
	}

	cases[0][0] = fastSpeed; 
	cases[0][1] = fastSpeed;

  cases[1][0] = 0;         
	cases[1][1] = fastSpeed;

  cases[3][0] = slowSpeed; 
	cases[3][1] = baseSpeed;

  cases[12][0] = baseSpeed; 
	cases[12][1] = baseSpeed;

  cases[32][0] = fastSpeed; 
	cases[32][1] = 0;

  cases[48][0] = baseSpeed; 
	cases[48][1] = slowSpeed;

  cases[63][0] = baseSpeed; 
	cases[63][1] = baseSpeed;
	// 
	// cases[0] = {fastSpeed,fastSpeed};
	// cases[1] = {0,fastSpeed};
	// cases[3] = {slowSpeed,baseSpeed};
	// // cases[6] = {0,slowSpeed};
	// cases[12] = {baseSpeed,baseSpeed};
	// // cases[14] = {baseSpeed,baseSpeed};
	// // cases[24] = {baseSpeed,baseSpeed};
	// // cases[28] = {baseSpeed,baseSpeed};
	// cases[32] = {fastSpeed,0};
	// cases[48] = {baseSpeed,slowSpeed};
	// cases[63] = {baseSpeed,baseSpeed};

}

void loop() 
{
	status = 0;
	if (digitalRead(IR_PINS[0]))
		status |= 0b100000;
	if (digitalRead(IR_PINS[1]))
		status |= 0b010000;
	if (digitalRead(IR_PINS[2]))
		status |= 0b001000;
	if ( digitalRead(IR_PINS[3]))
		status |= 0b000100;
	if (digitalRead(IR_PINS[4]))
		status |= 0b000010;
	if (digitalRead(IR_PINS[5]))
		status |= 0b000001;
	setMotors(cases[status][0], cases[status][1]);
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
  
  duration = pulseIn(ECHO_PIN, HIGH, 30000); 
  
  if (duration == 0) 
  	return 999;
  
  return duration * 0.034 / 2;
}