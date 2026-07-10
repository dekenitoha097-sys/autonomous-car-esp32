#include "motor_driver.h"

void setupMotors()
{
    pinMode(ENA, OUTPUT);
    pinMode(ENB, OUTPUT);
    pinMode(IN1, OUTPUT);
    pinMode(IN2, OUTPUT);
    pinMode(IN3, OUTPUT);
    pinMode(IN4, OUTPUT);
}

void moveForward()
{
    digitalWrite(IN1, HIGH);
    digitalWrite(IN2, LOW);
    digitalWrite(IN3, HIGH);
    digitalWrite(IN4, LOW);

    analogWrite(ENA, motor_speed); // Vitesse maximale
    analogWrite(ENB, motor_speed); // Vitesse maximale
}

void moveBackward()
{
    digitalWrite(IN1, LOW);
    digitalWrite(IN2, HIGH);
    digitalWrite(IN3, LOW);
    digitalWrite(IN4, HIGH);

    analogWrite(ENA, motor_speed); // Vitesse maximale
    analogWrite(ENB, motor_speed); // Vitesse maximale
}
void turnLeft()
{
    digitalWrite(IN1, LOW);
    digitalWrite(IN2, HIGH);
    digitalWrite(IN3, HIGH);
    digitalWrite(IN4, LOW);

    analogWrite(ENA, motor_speed); // Vitesse maximale
    analogWrite(ENB, motor_speed); // Vitesse maximale
}

void turnRight()
{
    digitalWrite(IN1, HIGH);
    digitalWrite(IN2, LOW);
    digitalWrite(IN3, LOW);
    digitalWrite(IN4, HIGH);

    analogWrite(ENA, motor_speed); // Vitesse maximale
    analogWrite(ENB, motor_speed); // Vitesse maximale
}

void stopMotors()
{
    digitalWrite(IN1, LOW);
    digitalWrite(IN2, LOW);
    digitalWrite(IN3, LOW);
    digitalWrite(IN4, LOW);

    analogWrite(ENA, 0);
    analogWrite(ENB, 0);
}


void followLine()
{
    bool left = digitalRead(LEFT_IR);
    bool right = digitalRead(RIGHT_IR);

    if (!left && !right)
    {
        moveForward();
    }
    else if (left && !right)
    {
        turnLeft();
    }
    else if (!left && right)
    {
        turnRight();
    }
    else
    {
        moveForward();
    }
}