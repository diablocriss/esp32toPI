#pragma once
#include <Arduino.h>

// Khởi tạo và gửi thông báo sẵn sàng về Pi
void protocol_init();

// Xử lý một dòng JSON nhận được từ Pi
// line: chuỗi đã được trim, không chứa '\n'
void protocol_process(const char* line);

// Gửi FSM event về Pi (ESP32 → Pi)
// Dùng khi ESP32 tự phát hiện sự kiện (người dùng, giọng nói, v.v.)
void protocol_send_event(const char* event);
