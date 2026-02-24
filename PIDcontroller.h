#ifndef PID_H
#define PID_H
#include <Arduino.h>
#include <stdint.h>
#include "TCRT5000.h"
#include <stdint.h>
extern uint8_t L2, L1, C, R1, R2;
float PID_calculation();
#endif 