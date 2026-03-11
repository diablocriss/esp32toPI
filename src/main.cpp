#include <Arduino.h>
#include "config.h"
#include "protocol.h"
#include "motor.h"
#include "led.h"

// ─── Buffer nhận dữ liệu serial ──────────────────────────────────────────────
static char rx_buf[JSON_BUF_SIZE];
static int  rx_idx = 0;

// ─── Xử lý từng ký tự serial ─────────────────────────────────────────────────
static void serial_rx_task() {
    while (PI_SERIAL.available()) {
        char c = (char)PI_SERIAL.read();

        if (c == '\n' || c == '\r') {
            if (rx_idx > 0) {
                rx_buf[rx_idx] = '\0';
                protocol_process(rx_buf);
                rx_idx = 0;
            }
        } else {
            if (rx_idx < JSON_BUF_SIZE - 1) {
                rx_buf[rx_idx++] = c;
            } else {
                // Buffer overflow: reset và ghi log
                rx_idx = 0;
                PI_SERIAL.println("LOG: RX buffer overflow, resetting");
            }
        }
    }
}

// ─── Startup LED sequence ─────────────────────────────────────────────────────
static void startup_blink() {
    led_set(0, 0, 255);   // Blue = booting
    delay(300);
    led_set(255, 100, 0); // Orange = initializing motors
    delay(300);
    led_set(0, 255, 0);   // Green = ready
    delay(400);
    led_off();
}

// ─────────────────────────────────────────────────────────────────────────────

void setup() {
    PI_SERIAL.begin(PI_BAUD);

    // Đợi serial ổn định (quan trọng khi Pi mới kết nối)
    delay(100);

    led_init();
    motor_init();

    startup_blink();

    // Thông báo sẵn sàng về Pi
    protocol_init();
}

void loop() {
    serial_rx_task();

    // ── Đây là nơi thêm logic phát hiện sự kiện tự động ──
    //
    // Ví dụ: phát hiện người qua PIR sensor
    //   if (digitalRead(PIN_PIR) == HIGH) {
    //       protocol_send_event("EVT_PERSON_DETECTED");
    //   }
    //
    // Ví dụ: phát hiện giọng nói qua mic threshold
    //   if (analogRead(PIN_MIC_ADC) > VOICE_THRESHOLD) {
    //       protocol_send_event("EVT_VOICE_CMD");
    //   }
    //
    // Ví dụ: kết thúc phát âm thanh (TTS done)
    //   if (tts_is_done()) {
    //       protocol_send_event("EVT_RESPONSE_DONE");
    //   }
}
