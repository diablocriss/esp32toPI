#pragma once

// ─── Serial giao tiếp với Raspberry Pi ─────────────────────────────────────
// Pi kết nối ESP32 qua USB (/dev/ttyACM0 phía Pi)
#define PI_SERIAL   Serial
#define PI_BAUD     115200
#define JSON_BUF_SIZE 512

// ─── Servo pins ─────────────────────────────────────────────────────────────
#define PIN_NECK_YAW    13
#define PIN_NECK_PITCH  12
#define PIN_JAW         14
#define PIN_EYELID      27
#define PIN_EYE_H       26
#define PIN_EYE_V       25

// Pulse width giới hạn của servo (microseconds)
#define SERVO_MIN_US    500
#define SERVO_MAX_US    2500

// ─── Giới hạn góc motor (khớp với server protocol.h) ───────────────────────
#define NECK_YAW_MIN    -70
#define NECK_YAW_MAX     70
#define NECK_PITCH_MIN  -55
#define NECK_PITCH_MAX   55
#define JAW_MIN          0
#define JAW_MAX          40
#define EYELID_MIN       0
#define EYELID_MAX       30
#define EYE_H_MIN       -30
#define EYE_H_MAX        30
#define EYE_V_MIN       -30
#define EYE_V_MAX        30

// ─── FastLED (addressable LED: WS2812B, SK6812, v.v.) ───────────────────────
// Đổi PIN_LED_DATA sang đúng GPIO đang nối với DIN của LED strip
#define PIN_LED_DATA    48      // GPIO mặc định (thường là RGB LED onboard S3)
#define LED_TYPE        WS2812B
#define LED_COLOR_ORDER GRB
#define LED_NUM         1       // Số lượng LED trên strip

// ─── Microphone ADC ─────────────────────────────────────────────────────────
// ESP32-S3: ADC1 = GPIO 1–10, ADC2 = GPIO 11–20 (tránh dùng ADC2 khi WiFi bật)
#define PIN_MIC_ADC     4       // ADC1_CH3 trên S3
#define MIC_ADC_MIN     100     // Ngưỡng tối thiểu (không bị float)
#define MIC_ADC_MAX     3900    // Ngưỡng tối đa (không bị bão hòa)
