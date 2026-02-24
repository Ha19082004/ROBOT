#ifndef TCRT5000_H
#define TCRT5000_H
#include <Arduino.h>
#include <stdint.h>
// Khai báo chân cảm biến dò line
#define s1  35
#define s2  34
#define s3  25
#define s4  33
#define s5  32

void TCRT5000_setup();
void read_TCR5000();
#endif