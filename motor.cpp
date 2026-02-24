#include "motor.h"

//setup cho motor
void motor_setup(){
//cấu hình chế độ chân cho mạch điều khiển l298n
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);
  pinMode(ENA, OUTPUT);
  pinMode(ENB, OUTPUT);
  
}
void stop() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);
  Serial.println("idle");
}
void motor(int left_speed, int right_speed) {
  // --- ĐỘNG CƠ TRÁI ---
  if (left_speed >= 0) {
    digitalWrite(IN3, HIGH);
    digitalWrite(IN4, LOW);
  } else {
    digitalWrite(IN3, LOW);
    digitalWrite(IN4, HIGH);
    left_speed = -left_speed; // Lấy trị tuyệt đối để băm xung
  }

  // --- ĐỘNG CƠ PHẢI ---
  if (right_speed >= 0) {
    digitalWrite(IN1, HIGH);
    digitalWrite(IN2, LOW);
  } else {
    digitalWrite(IN1, LOW);
    digitalWrite(IN2, HIGH);
    right_speed = -right_speed;
  }
  // Giới hạn trên
  if (left_speed  > MAX_SPEED) left_speed  = MAX_SPEED;
  if (right_speed > MAX_SPEED) right_speed = MAX_SPEED;

  // //Giới hạn dưới (rất quan trọng)
  // if (left_speed > 0 && left_speed  < MIN_SPEED) left_speed  = MIN_SPEED;
  // if (right_speed > 0 && right_speed < MIN_SPEED) right_speed = MIN_SPEED;

  Serial.print("left,right: ");Serial.print(left_speed); Serial.print("      ");Serial.print(right_speed);
  Serial.print("      ");Serial.print(L1); Serial.print("      ");Serial.print(L2); Serial.print("      ");Serial.print(C); Serial.print("      ");Serial.print(R1);
  Serial.print("      ");Serial.print(R2); Serial.print("      ");Serial.print(error);Serial.print("      ");Serial.println(PID);
  analogWrite(ENA, right_speed);
  analogWrite(ENB, left_speed);
}
void motor2(int left_speed, int right_speed) {
  // --- ĐỘNG CƠ TRÁI ---
  if (left_speed >= 0) {
    digitalWrite(IN3, HIGH);
    digitalWrite(IN4, LOW);
  } else {
    digitalWrite(IN3, LOW);
    digitalWrite(IN4, HIGH);
    left_speed = -left_speed; // Lấy trị tuyệt đối để băm xung
  }

  // --- ĐỘNG CƠ PHẢI ---
  if (right_speed >= 0) {
    digitalWrite(IN1, HIGH);
    digitalWrite(IN2, LOW);
  } else {
    digitalWrite(IN1, LOW);
    digitalWrite(IN2, HIGH);
    right_speed = -right_speed;
  }
  // Giới hạn trên
  if (left_speed  > MANUAL_SPEED) left_speed  = MANUAL_SPEED;
  if (right_speed > MANUAL_SPEED) right_speed = MANUAL_SPEED;

  // //Giới hạn dưới (rất quan trọng)
  // if (left_speed > 0 && left_speed  < MIN_SPEED) left_speed  = MIN_SPEED;
  // if (right_speed > 0 && right_speed < MIN_SPEED) right_speed = MIN_SPEED;

  Serial.print("left,right: ");Serial.print(left_speed); Serial.print("      ");Serial.print(right_speed);
  Serial.print("      ");Serial.print(L1); Serial.print("      ");Serial.print(L2); Serial.print("      ");Serial.print(C); Serial.print("      ");Serial.print(R1);
  Serial.print("      ");Serial.print(R2); Serial.print("      ");Serial.print(error);Serial.print("      ");Serial.println(PID);
  analogWrite(ENA, right_speed);
  analogWrite(ENB, left_speed);
}
