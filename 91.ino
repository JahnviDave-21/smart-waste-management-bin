#include <Servo.h>

// -------- Sensor 1 (Lid) --------
#define TRIG1 9
#define ECHO1 10

// -------- Sensor 2 (Bin Level) --------
#define TRIG2 6
#define ECHO2 7

// -------- Servo --------
#define SERVO_PIN 11

// -------- LEDs --------
#define GREEN_LED 3
#define RED_LED 4

// -------- Settings --------
#define OPEN_DISTANCE 20
#define FULL_DISTANCE 8

Servo servo;

// Store last valid bin state
bool binFull = false;

// -------- Distance Function --------
long getDistance(int trigPin, int echoPin)
{
  long duration;
  long distance;

  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);

  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);

  digitalWrite(trigPin, LOW);

  duration = pulseIn(echoPin, HIGH, 30000);

  // No reading
  if (duration == 0)
  {
    return -1;
  }

  distance = duration * 0.034 / 2;

  return distance;
}

void setup()
{
  Serial.begin(9600);

  pinMode(TRIG1, OUTPUT);
  pinMode(ECHO1, INPUT);

  pinMode(TRIG2, OUTPUT);
  pinMode(ECHO2, INPUT);

  pinMode(GREEN_LED, OUTPUT);
  pinMode(RED_LED, OUTPUT);

  servo.attach(SERVO_PIN);

  servo.write(0);
}

void loop()
{
  // -------- HAND SENSOR --------
  long handDistance = getDistance(TRIG1, ECHO1);

  if (handDistance > 0 && handDistance <= OPEN_DISTANCE)
  {
    servo.write(90);

    delay(1500);

    servo.write(0);
  }

  delay(200);

  // -------- BIN SENSOR --------
  long binDistance = getDistance(TRIG2, ECHO2);

  // Ignore invalid readings
  if (binDistance > 0 && binDistance < 50)
  {
    // FULL BIN
    if (binDistance > FULL_DISTANCE)
    {
      binFull = true;
    }

    // EMPTY BIN
    else
    {
      binFull = false;
    }
  }

  // -------- LED STATUS --------

  if (binFull == true)
  {
    digitalWrite(RED_LED, HIGH);
    digitalWrite(GREEN_LED, LOW);

    Serial.println("BIN STATUS: FULL");
  }
  else
  {
    digitalWrite(RED_LED, LOW);
    digitalWrite(GREEN_LED, HIGH);

    Serial.println("BIN STATUS: EMPTY");
  }

  // -------- SERIAL MONITOR --------

  Serial.print("Hand Distance: ");
  Serial.print(handDistance);

  Serial.print(" cm   ");

  Serial.print("Bin Distance: ");
  Serial.print(binDistance);

  Serial.println(" cm");

  Serial.println("--------------------");

  delay(1000);
}