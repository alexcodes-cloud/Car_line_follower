// --- PINS ---
const int ENA = 5, IN1 = 8, IN2 = 9, IN3 = 10, IN4 = 11, ENB = 3;

// IR — physical order: 12=far-left, A0=mid-left, A1=near-left,
//                      A2=near-right, A3=mid-right, 2=far-right
const int IR_PINS[] = {12, A0, A1, A2, A3, 2};

// WHY: Weights are INVERTED vs classic line-follow.
// Robot lives on WHITE. BLACK = danger = steer away.
// Left sensor sees black  → robot must turn RIGHT → positive error
// Right sensor sees black → robot must turn LEFT  → negative error
// So far-left seeing black gives the biggest right-steer (+30),
// and far-right seeing black gives the biggest left-steer (-30).
int weights[] = {30, 20, 10, -10, -20, -30};

// Ultrasonic
const int TRIG_PIN = 7;
const int ECHO_PIN = 6;
long distance = 0;
long duration = 0;

// Error
float error = 0;
float lastError = 0;
float weightedSum = 0;
int activeIR = 0;
bool onWhite = false; // true when no sensor sees black (safe zone)

// PD
float P = 0;
float Kp = 3.5;
float Kd = 7.0;
float D = 0;
float pdOutput = 0;

// Speed
int baseSpeed = 100;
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


unsigned long onWhiteTimer = 0;
const int WHITE_TIMEOUT = 400;

float preWhiteError = 0;

void loop() {
  distance = getDistance();
  error = getError();

  if (distance < 12) {
    int avoidPower = 10 * (12 - distance);
    setMotors(baseSpeed, baseSpeed);
    delay(500);
    setMotors(baseSpeed - avoidPower, baseSpeed + avoidPower);
    lastError = error;
    onWhiteTimer = 0;
  } else {
    P = Kp * error;
    D = Kd * (error - lastError);
    pdOutput = P + D;

    // KEY CHANGE: don't compute speed off the decaying held error.
    // Use the last *real* (sensor-confirmed) error for speed while blind.
    float speedRefError = onWhite ? preWhiteError : error;
    int dynamicBase = baseSpeed - constrain(abs(speedRefError) * 1.5, 0, 30);

    leftSpeed  = dynamicBase + pdOutput;
    rightSpeed = dynamicBase - pdOutput;
    setMotors(leftSpeed, rightSpeed);

    if (onWhite) {
      if (onWhiteTimer == 0) onWhiteTimer = millis();
      if (millis() - onWhiteTimer > WHITE_TIMEOUT) {
        lastError = lastError * 0.85;
        preWhiteError *= 0.85; // let speed recover too, but only after confirmed exit
      }
    } else {
      onWhiteTimer = 0;
      preWhiteError = error; // remember the real error right before losing the line
      lastError = error;
    }
  }
}

float getError() {
  weightedSum = 0;
  activeIR = 0;

  for (int i = 0; i < 6; i++) {
    if (digitalRead(IR_PINS[i]) == HIGH) { // HIGH = black line detected
      weightedSum += weights[i];
      activeIR++;
    }
  }

  if (activeIR != 0) {
    onWhite = false;
    return (weightedSum / activeIR); // WHY: removed 0.3 trim — meaningless on ±30 scale
  }

  // No sensor sees black = robot is fully on white (good zone)
  // WHY: return lastError to keep steering in the same direction
  // so the robot curves back toward the line it just bounced off.
  onWhite = true;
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

  if (rightSpeed >= 0) {
    digitalWrite(IN3, HIGH);
    digitalWrite(IN4, LOW);
  } else {
    digitalWrite(IN3, LOW);
    digitalWrite(IN4, HIGH);
    rightSpeed = -rightSpeed;
  }

  static bool wasMoving = false;
  bool wantsToMove = (leftSpeed > 0 || rightSpeed > 0);

  if (wantsToMove && !wasMoving) {
    for (int i = 0; i < 3; i++) {
      analogWrite(ENA, 255);
      analogWrite(ENB, 255);
      delay(20);
      analogWrite(ENA, 0);
      analogWrite(ENB, 0);
      delay(10);
    }
  }

  analogWrite(ENA, constrain(leftSpeed, 0, 255));
  analogWrite(ENB, constrain(rightSpeed, 0, 255));

  wasMoving = wantsToMove;
}

int getDistance() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  duration = pulseIn(ECHO_PIN, HIGH, 15000);

  if (duration == 0)
    return 999;

  return duration * 0.034 / 2;
}
