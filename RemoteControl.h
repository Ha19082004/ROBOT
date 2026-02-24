#ifndef REMOTECONTROL_H
#define REMOTECONTROL_H

#include <Arduino.h>
#include <Bluepad32.h> // Thư viện mới
#include "motor.h" 

extern int robotMode; // 0: Auto, 1: Manual

void RemoteControl_setup();
void RemoteControl_loop();

#endif