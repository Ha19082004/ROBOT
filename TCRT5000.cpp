#include "TCRT5000.h"
#include <stdint.h>
//biến chứa giá trị cảm biến 
uint8_t L2, L1, C, R1, R2;

// #define sensorNumber 6  //number of sensor in the array
// int sensor[sensorNumber];

// //threshold need to be adjusted according to analog value in black surface (maximum) and white surface (minimum).
// //calculate threshold = (max analog value + min analog value) / 2.
// int threshold[sensorNumber] = { 300, 300, 300, 300, 300, 300 };

void TCRT5000_setup() {
  //cấu hình chân cho cảm biến hồng ngoại
  pinMode(s1, INPUT);
  pinMode(s2, INPUT);
  pinMode(s3, INPUT);
  pinMode(s4, INPUT);
  pinMode(s5, INPUT);
}
void read_TCR5000(){
  L1 = digitalRead(s1);
  L2 = digitalRead(s2);
  C = digitalRead(s3);
  R1 = digitalRead(s4);
  R2 = digitalRead(s5);
}
// void read_sensor() {
//   line_position = 0;
//   sensor_sum = 0;

//   for (byte i = 0; i < sensorNumber; i++) {
//     sensor[i] = analogRead(i);
//     if (sensor[i] > threshold[i]) sensor[i] = 1;  //if your sensor gives higest (>900) analog value in white then replce it with 0
//     else sensor[i] = 0;                           //if your sensor gives lowest analog value (50-100) in black then replce it with 1
//     //Example:
//     //if (sensor[i] > threshold[i]) sensor[i] = 0; //uncomment 223 and 224 Number line
//     //else sensor[i] = 1;                         //and make comment 220 and 221 Number line
//   }

//   sensor_sum = (sensor[0] + sensor[1] + sensor[2] + sensor[3] + sensor[4] + sensor[5]);
//   line_position = (sensor[0] * 1 + sensor[1] * 2 + sensor[2] * 3 + sensor[3] * 4 + sensor[4] * 5 + sensor[5] * 6);
//   if (sensor_sum) calculated_pos = line_position / sensor_sum;
// }