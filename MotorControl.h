#ifndef MOTOR_CONTROL_H
#define MOTOR_CONTROL_H

#include <Arduino.h>

void initMotor();
void pohniMotorem(bool smer, int kroky);

#endif