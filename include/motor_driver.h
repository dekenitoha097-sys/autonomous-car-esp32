#ifndef MOTOR_DRIVER_H
#define MOTOR_DRIVER_H

#include "config.h"

void setupMotors();
void moveForward();
void moveBackward();
void turnLeft();
void turnRight();
void stopMotors();

void followLine();


#endif // MOTOR_DRIVER_H
    