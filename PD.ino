// --- PINS ---
const int ENA = 5, IN1 = 8, IN2 = 9, IN3 = 10, IN4 = 11, ENB = 3;

//IR
const int IR_PINS[] = { 12, A0, A1, A2, A3, 2 };
int weights[] = { -3, -2, -1, 1, 2, 3 };

// ultrasonic
const int TRIG_PIN = 7;
const int ECHO_PIN = 6;
const int TRIG_PIN2 = 3;
const int ECHO_PIN2 = 13;
long distance = 0;
long distance2 = 0;
long duration = 0;

//error
float error = 0;
float lastError = 0;
float weightedSum = 0;
int activeIR = 0;

//p
float P = 0;
float Kp = 80;

//D
float Kd = 160;  // kd >>> kp
float D = 0;
float pdOutput = 0;

//speed
int baseSpeed = 200;
int leftSpeed = 0;
int rightSpeed = 0;


void setup() {
	for (int i = 0; i < 6; i++)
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

void loop() {
	distance = getDistance(TRIG_PIN, ECHO_PIN);
	distance2 = getDistance(TRIG_PIN2, ECHO_PIN2);
	if (distance < 10)
		setMotors(baseSpeed + 10 * (distance - 7), baseSpeed - 10 * (distance - 7));
	else if (distance2 < 10)
		setMotors(baseSpeed, 0);
	else {
		error = getError();
		P = Kp * error;
		D = Kd * (error - lastError);
		pdOutput = P + D;
		leftSpeed = baseSpeed + pdOutput;
		rightSpeed = baseSpeed - pdOutput;

		setMotors(leftSpeed, rightSpeed);
		lastError = error;
	}
}

float getError() {
	weightedSum = 0;
	activeIR = 0;
	for (int i = 0; i < 6; i++) {
		if (digitalRead(IR_PINS[i]) == HIGH) {
			weightedSum += weights[i];
			activeIR++;
		}
	}
	if (activeIR != 0)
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

long getDistance(int T, int E) {
	digitalWrite( T, LOW);
	delayMicroseconds(2);
	digitalWrite( T, HIGH);
	delayMicroseconds(10);
	digitalWrite( T, LOW);

	duration = pulseIn(E, HIGH, 30000);

	if (duration == 0)
		return 999;

	return duration * 0.034 / 2;
}