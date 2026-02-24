#ifndef MOTOR_H 
#define MOTOR_H
#include <Arduino.h>
#include <stdint.h>
#include "PIDcontroller.h"
#include "TCRT5000.h"
// Khai báo chân điều khiển động cơ (L298N)
#define ENA 16    // PWM điều khiển tốc độ động cơ Phải
#define IN1 18    // Điều khiển chiều động cơ Phải
#define IN2 19
#define ENB 17   // PWM điều khiển tốc độ động cơ Trái
#define IN3 22    // Điều khiển chiều động cơ Trái
#define IN4 23
#define MIN_SPEED  40        // tốc độ min
#define MAX_SPEED  120       // tốc độ max
#define BASE_SPEED 60       // tốc độ chạy thẳng (giảm để ổn định tại cua)
#define MANUAL_SPEED 200     // Tốc độ chạy tay
extern uint8_t L2, L1, C, R1, R2;
extern float error; 
extern float PID ;
void motor_setup();
void motor(int left, int right);
void motor2(int left, int right);
void stop();
#endif
