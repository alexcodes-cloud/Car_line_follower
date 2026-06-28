
// driver motor (l298n)
#define IN1 9
#define IN2 8
#define IN3 11
#define IN4 10
#define ENA 5
#define ENB 3

// Ultrasonic
#define FRONT_ECHO 12
#define FRONT_TRIG 13
#define SIDE_ECHO 6
#define SIDE_TRIG 7


// InfraRouge pins
#define IR1 A0
#define IR3 A2
#define IR4 A3


// InfraRouge output defines
#define BLACK 0
#define WHITE 1


// Speed defines
#define SLOW 50
#define FAST 250
#define REGULAR 200



void move_forward()
{
  analogWrite(ENA, REGULAR);
  analogWrite(ENB, REGULAR);

  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
}

void move_backward()
{
  analogWrite(ENA, REGULAR);
  analogWrite(ENB, REGULAR);

  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
}

void turn_left()
{
  analogWrite(ENA, FAST);
  analogWrite(ENB, SLOW);

  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
}

void turn_right()
{
  analogWrite(ENA, SLOW);
  analogWrite(ENB, FAST);

  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
}

void brake_car()
{
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);
}

// get the distance from any ultrasonic
long get_distance(int trig, int echo)
{
    digitalWrite(trig, LOW);
    delayMicroseconds(2);

    digitalWrite(trig, HIGH);
    delayMicroseconds(10);

    digitalWrite(trig, LOW);

    long duration = pulseIn(echo, HIGH); // time problem
    long distance = duration * 0.034 / 2;

    return distance;
}

void setup() {
  /* Driver setups */
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);
  pinMode(ENA, OUTPUT);
  pinMode(ENB, OUTPUT);

  /* Ultrasonic */
  pinMode(FRONT_TRIG, OUTPUT);
  pinMode(FRONT_ECHO, INPUT);
  pinMode(SIDE_TRIG, OUTPUT);
  pinMode(SIDE_ECHO, INPUT);

  /* InfraRouge*/
  pinMode(IR1, INPUT);
  pinMode(IR3, INPUT);
  pinMode(IR4, INPUT);

  Serial.begin(9600);
}

void loop()
{
    long distance = get_distance(FRONT_TRIG, FRONT_ECHO);

    if (distance <= 20)
    {
        brake_car();
        return ;
    }

    int left = digitalRead(IR1);
    int middle = digitalRead(IR3);
    int right = digitalRead(IR4);


    // Centered on the line
    if (left == WHITE && middle == BLACK && right == WHITE)
    {
        move_forward();
    }

    // Line is on the left
    else if (left == BLACK)
    {
        turn_left();
    }

    // Line is on the right
    else if (right == BLACK)
    {
        turn_right();
    }

    // Lost the line
    else
    {
        brake_car();
    }
}
// driver motor (l298n)
#define IN1 9
#define IN2 8
#define IN3 11
#define IN4 10
#define enA 5
#define enB 3

// Ultrasonic
#define f_echo 12
#define f_trig 13
#define l_echo 6
#define l_trig 7


// InfraRouge pins
#define IR1 A0
#define IR2 A1
#define IR3 A2
#define IR4 A3

void move_forward()
{
  analogWrite(enA, 190);
  analogWrite(enB, 250);

  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
}

void move_backward()
{
  analogWrite(enA, 200);
  analogWrite(enB, 200);

  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
}

void turn_left()
{
  analogWrite(enA, 255);
  analogWrite(enB, 50);

  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
}

void turn_right()
{
  analogWrite(enA, 50);
  analogWrite(enB, 255);

  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
}

void break_car()
{
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);
}

long front_distance()
{
    digitalWrite(f_trig, LOW);
    delayMicroseconds(2);

    digitalWrite(f_trig, HIGH);
    delayMicroseconds(10);

    digitalWrite(f_trig, LOW);

    long duration = pulseIn(f_echo, HIGH);
    long distance = duration * 0.034 / 2;

    return distance;
}

void setup() {
  /* Driver setups */
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);
  pinMode(enA, OUTPUT);
  pinMode(enB, OUTPUT);

  /* Ultrasonic */
  pinMode(f_trig, OUTPUT);
  pinMode(f_echo, INPUT);
  pinMode(l_trig, OUTPUT);
  pinMode(l_echo, INPUT);

  /* InfraRouge*/
  pinMode(IR1, INPUT);
  pinMode(IR2, INPUT);
  pinMode(IR3, INPUT);
  pinMode(IR4, INPUT);

  Serial.begin(9600);
}

void loop()
{
    // long distance = front_distance();

    // Serial.println(distance);

    // if (distance <= 20)
    // {
    //     break_car();
    //     return ;
    // }

    int s1 = digitalRead(IR1);
    int s3 = digitalRead(IR3);
    int s4 = digitalRead(IR4);

    Serial.print(s1);
    Serial.print(" ");
    Serial.print(s3);
    Serial.print(" ");
    Serial.println(s4);

    // Centered on the line
    if ((s3 == LOW) ||
        (s1 == HIGH && s3 == LOW && s4 == HIGH))
    {
        move_forward();
    }

    // Line is on the left
    else if (s1 == LOW)
    {
        turn_left();
    }

    // Line is on the right
    else if (s4 == LOW)
    {
        turn_right();
    }

    // Lost the line
    else
    {
        break_car();
    }
}
