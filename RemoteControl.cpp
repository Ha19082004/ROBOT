#include "RemoteControl.h"
#include "PIDcontroller.h"
#include <ESP32Servo.h> // Thư viện Servo

// --- KHAI BÁO BIẾN ---
ControllerPtr myControllers[BP32_MAX_GAMEPADS];
int robotMode = 1;      
int baseSpeed = 200;    
bool isTurbo = true;    

// --- KHAI BÁO SERVO ---
Servo armServo;  // Servo nâng hạ
Servo gripServo; // Servo kẹp

// Chân kết nối
#define PIN_ARM 13
#define PIN_GRIP 12

// Biến lưu góc quay hiện tại
int armAngle = 90;  // Vị trí giữa
int gripAngle = 90; // Vị trí giữa

// Giới hạn góc quay (Cần chỉnh lại cho khớp với cơ khí của bạn)
// Cẩn thận: Đừng để Servo quay quá giới hạn cơ khí kẻo vỡ bánh răng
#define ARM_MIN 40   // Hạ thấp nhất
#define ARM_MAX 160  // Nâng cao nhất
#define GRIP_OPEN 140 // Mở hết cỡ
#define GRIP_CLOSE 60 // Kẹp chặt nhất

// Tốc độ di chuyển Servo (Delay mili giây giữa các bước chuyển động)
unsigned long lastServoTime = 0;
const int servoDelay = 15; // Càng nhỏ càng nhanh

// --- CÁC HÀM CALLBACK (GIỮ NGUYÊN) ---
void onConnectedController(ControllerPtr ctl) {
    bool foundEmptySlot = false;
    for (int i = 0; i < BP32_MAX_GAMEPADS; i++) {
        if (myControllers[i] == nullptr) {
            Serial.printf("CALLBACK: Controller connected, index=%d\n", i);
            myControllers[i] = ctl;
            foundEmptySlot = true;
            // Báo hiệu kết nối
            ctl->setColorLED(0, 0, 255); 
            ctl->playDualRumble(0, 200, 0x80, 0x40);
            break;
        }
    }
}

void onDisconnectedController(ControllerPtr ctl) {
    for (int i = 0; i < BP32_MAX_GAMEPADS; i++) {
        if (myControllers[i] == ctl) {
            Serial.printf("CALLBACK: Controller disconnected\n");
            myControllers[i] = nullptr;
            break;
        }
    }
}

// --- HÀM XỬ LÝ GAMEPAD ---
void processGamepad(ControllerPtr ctl) {
    // 1. CHỨC NĂNG XE (GIỮ NGUYÊN)
    if (ctl->b()) { 
        robotMode = !robotMode;
        if (robotMode == 0) {
            Serial.println("-> AUTO MODE");  
            motor(0, 0);
            ctl->setColorLED(0, 255, 0); 
        } else {
            Serial.println("-> MANUAL MODE");
            motor2(0, 0); 
            ctl->setColorLED(0, 0, 255);
        }
        delay(250); 
    }

    if (ctl->y()) { 
        isTurbo = !isTurbo;
        baseSpeed = isTurbo ? 220 : 120;
        Serial.println(isTurbo ? "Speed: TURBO" : "Speed: PRECISION");
        delay(250);
    }

    // 2. ĐIỀU KHIỂN CÁNH TAY ROBOT (THÊM MỚI)
    // Dùng hàm millis() để làm mượt chuyển động, không dùng delay() gây khựng xe
    if (millis() - lastServoTime > servoDelay) {
        
        // --- KHỚP NÂNG HẠ (D-PAD LÊN/XUỐNG) ---
        // 0x01 là Lên, 0x02 là Xuống (Kiểm tra bitmask Dpad)
        if (ctl->dpad() == 0x01) { 
            armAngle += 2; // Tăng góc (Nâng lên)
            if (armAngle > ARM_MAX) armAngle = ARM_MAX;
        }
        if (ctl->dpad() == 0x02) { 
            armAngle -= 2; // Giảm góc (Hạ xuống)
            if (armAngle < ARM_MIN) armAngle = ARM_MIN;
        }

        // --- KHỚP KẸP (NÚT R1 / L1) ---
        if (ctl->r1()) { // R1: Kẹp vào
            gripAngle -= 2; // Giả sử giảm góc là kẹp
            if (gripAngle < GRIP_CLOSE) gripAngle = GRIP_CLOSE;
        }
        if (ctl->l1()) { // L1: Nhả ra
            gripAngle += 2; // Giả sử tăng góc là mở
            if (gripAngle > GRIP_OPEN) gripAngle = GRIP_OPEN;
        }

        // Gửi lệnh ra Servo
        armServo.write(armAngle);
        gripServo.write(gripAngle);
        
        lastServoTime = millis();
    }

    if (robotMode == 0) return; 

    // 3. ĐIỀU KHIỂN BÁNH XE (ANALOG)
    int axisY = -(ctl->axisY()); 
    int axisX = ctl->axisRX();   

    if (abs(axisY) < 15) axisY = 0; 
    if (abs(axisX) < 15) axisX = 0;

    int forwardSpeed = map(axisY, -512, 512, -baseSpeed, baseSpeed);
    int turnSpeed    = map(axisX, -512, 512, -baseSpeed, baseSpeed);

    motor2(forwardSpeed + turnSpeed, forwardSpeed - turnSpeed);
}

void processControllers() {
    for (auto myController : myControllers) {
        if (myController && myController->isConnected() && myController->hasData()) {
            if (myController->isGamepad()) processGamepad(myController);
        }
    }
}

// --- SETUP ---
void RemoteControl_setup() {
    Serial.printf("Firmware: %s\n", BP32.firmwareVersion());
    
    // Setup Bluepad32
    BP32.setup(&onConnectedController, &onDisconnectedController);
    // BP32.forgetBluetoothKeys(); // Đã khóa lại theo yêu cầu trước
    BP32.enableVirtualDevice(false);

    // Setup Servo
    // ESP32Servo cần set Min/Max Pulse Width để chạy mượt
    // SG90/MG90s/MG996R thường là 500-2400 hoặc 500-2500
    armServo.setPeriodHertz(50); 
    armServo.attach(PIN_ARM, 500, 2400);
    
    gripServo.setPeriodHertz(50);
    gripServo.attach(PIN_GRIP, 500, 2400);

    // Đưa về vị trí khởi động an toàn
    armServo.write(armAngle);
    gripServo.write(gripAngle);
    
    Serial.println("Arm & Gripper Ready!");
}

// --- LOOP ---
void RemoteControl_loop() {
    bool dataUpdated = BP32.update();
    if (dataUpdated) {
        processControllers();
    }
}