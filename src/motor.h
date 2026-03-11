#pragma once
#include <Arduino.h>

void motor_init();

// Đặt góc cho tất cả servo cùng lúc
// Giá trị sẽ được clamp tự động theo giới hạn phần cứng
void motor_set(int neck_yaw, int neck_pitch, int jaw,
               int eyelid, int eye_h, int eye_v);

// Reset về vị trí trung tâm
void motor_center();
