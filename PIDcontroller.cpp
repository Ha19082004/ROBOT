#include "PIDcontroller.h"

// [S1] [S2] [S3] [S4] [S5]
// Gán trọng số:
// -2   -1    0   +1   +2

// Giá trị lỗi và PID
float error = 0;    //gia tri error hiện tại
float previous_error = 0;   //gia tri error trước đó 1 mẫu
float P = 0, I = 0, D = 0;  //biến lưu giá trị PID từ error
float Kp = 50;  //he so proportional (tăng để phản ứng nhanh hơn)
float Ki = 0; //he so integral (sửa lỗi tích lũy)
float Kd = 0;  //he so derivative (giảm dao động tại cua)
float PID_value = 0;// giá trị PID cuối cùng
unsigned long timenow = 0;
unsigned long lastime = 0;
float distime = 0;
float sum;
float PID_calculation(){
    timenow = millis();
    distime = (timenow - lastime)/1000.0;
    lastime = timenow;
    if (distime <= 0) distime = 0.001;

    read_TCR5000();
    sum = L1 + L2 + C + R1 + R2;

    if (sum != 0) {
        error = (L1*(-2) + L2*(-1) + C*0 + R1*1 + R2*2) / (float)sum; 
        // error = (tổng trọng số của cảm biến thấy line) / (số cảm biến thấy line)
    } else {
        error = previous_error;   // hoặc ±2 tùy hướng
    }
    P = error;
    I += error*distime;
    I = constrain(I, -1.5, 1.5);   // chống windup
    // D = (error - previous_error)/distime;
    D = error - previous_error;   // D rời rạc, KHÔNG chia dt

    PID_value = Kp * P + Ki * I + Kd * D;
    previous_error = error;
    return PID_value;
}

