#include <Arduino.h>
#include <stdint.h>
#include "motor.h"
#include "TCRT5000.h"
#include "PIDcontroller.h"
#include "RemoteControl.h"
float PID = 0;
extern float sum;
extern uint8_t L2, L1, C, R1, R2;
int left;
int right;
void setup() {
  TCRT5000_setup();
  Serial.begin(9600);
  // 2. Chờ 2 giây để điện đóm ổn định (Rất quan trọng khi dùng Bluetooth)
  delay(2000);  
  motor_setup();
  RemoteControl_setup(); 
}

void loop() {
  RemoteControl_loop(); 
    // Nếu đang ở chế độ MANUAL thì không chạy PID
    if (robotMode == 1) {
      return;
    }

  // --- PHẦN CODE PID DÒ LINE (Chỉ chạy khi robotMode == 0) ---
    read_TCR5000();
    sum = L1 + L2 + C + R1 + R2;
  // Xử lý mất line
  // if (sum == 0) {
  //   motor(0, 0);
  //   return; 
  // } else if (sum == 5) {
  //   motor(BASE_SPEED, BASE_SPEED); 
  //   return;
  // }
  //Xử lý mất line
  if (sum == 5) {
    stop();
  }else{
    PID = PID_calculation();
    // Tính toán tốc độ
    left  = BASE_SPEED + PID;
    right = BASE_SPEED - PID;

    motor(left, right); 
  }


}
