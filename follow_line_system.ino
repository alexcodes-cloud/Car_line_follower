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

    Serial.print(left);
    Serial.print(" ");
    Serial.print(middle);
    Serial.print(" ");
    Serial.println(right);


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
