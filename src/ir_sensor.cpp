#include "ir_sensor.h"

int read_left_ir()
{
    return analogRead(LEFT_IR);
}

int read_right_ir()
{
    return analogRead(RIGHT_IR);
}