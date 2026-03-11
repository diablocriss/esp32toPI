#include "protocol.h"
#include "config.h"
#include "motor.h"
#include "led.h"
#include "hw_check.h"
#include <ArduinoJson.h>

// ─── Helpers gửi dữ liệu về Pi ───────────────────────────────────────────────

// Gửi log message: "LOG: <msg>\n"
// Pi sẽ broadcast {"event":"esp32_log","data":"<msg>"} lên web/MQTT
static void send_log(const char* msg) {
    PI_SERIAL.print("LOG: ");
    PI_SERIAL.println(msg);
}

// Gửi ACK xác nhận lệnh: "ACK:<cmd>\n"
// Pi đang chờ chuỗi này để xác nhận ESP32 đã nhận và thực thi
static void send_ack(const char* cmd) {
    PI_SERIAL.print("ACK:");
    PI_SERIAL.println(cmd);
}

// ─── Handlers cho từng lệnh ──────────────────────────────────────────────────

static void handle_ping() {
    // Callback: "ACK:PING\n"
    // Pi sẽ broadcast {"event":"ping_ack","data":"ok"} lên web
    send_ack("PING");
}

static void handle_check_hw() {
    HWStatus status = hw_check();

    // Callback: "HW:MIC=<0|1>,SPK=<0|1>\n"
    // Pi parse format này và broadcast JSON về web/MQTT
    PI_SERIAL.printf("HW:MIC=%d,SPK=%d\n",
                     status.mic ? 1 : 0,
                     status.spk ? 1 : 0);
}

static void handle_motor(JsonObject data) {
    int neck_yaw   = data["neck_yaw"]   | 0;
    int neck_pitch = data["neck_pitch"] | 0;
    int jaw        = data["jaw"]        | 0;
    int eyelid     = data["eyelid"]     | 0;
    int eye_h      = data["eye_h"]      | 0;
    int eye_v      = data["eye_v"]      | 0;

    motor_set(neck_yaw, neck_pitch, jaw, eyelid, eye_h, eye_v);

    // Callback: "ACK:MOTOR\n"
    send_ack("MOTOR");
}

static void handle_led(JsonObject data) {
    uint8_t r = data["r"] | 0;
    uint8_t g = data["g"] | 0;
    uint8_t b = data["b"] | 0;

    led_set(r, g, b);

    // Callback: "ACK:LED\n"
    send_ack("LED");
}

static void handle_fsm(const char* state) {
    // Thực hiện hành động phần cứng tương ứng với trạng thái FSM
    if (strcmp(state, "IDLE") == 0) {
        motor_center();
        led_off();

    } else if (strcmp(state, "OBSERVE") == 0) {
        // Chế độ quan sát: mắt mở, nhìn thẳng, LED xanh dịu
        motor_set(0, 0, 0, 0, 0, 0);
        led_set(0, 30, 10);

    } else if (strcmp(state, "INTERACT") == 0) {
        // Chế độ tương tác: LED trắng, chuẩn tư thế
        motor_set(0, 5, 0, 0, 0, 0);
        led_set(80, 80, 80);

    } else if (strcmp(state, "RESPOND") == 0) {
        // Chế độ phản hồi: LED vàng, sẵn sàng nói
        led_set(100, 60, 0);

    } else if (strcmp(state, "RESET") == 0) {
        motor_center();
        led_off();
    }

    // Callback: "ACK:FSM\n"
    send_ack("FSM");
}

// ─── Public API ──────────────────────────────────────────────────────────────

void protocol_init() {
    // Gửi thông báo khởi động về Pi để Pi biết ESP32 đã sẵn sàng
    send_log("ESP32 RobotHead ready");
}

void protocol_process(const char* line) {
    if (line == nullptr || strlen(line) == 0) return;

    JsonDocument doc;
    DeserializationError err = deserializeJson(doc, line);

    if (err) {
        char msg[80];
        snprintf(msg, sizeof(msg), "JSON parse error: %s | input: %.40s", err.c_str(), line);
        send_log(msg);
        return;
    }

    const char* cmd = doc["cmd"];
    if (cmd == nullptr) {
        send_log("Missing 'cmd' field in JSON");
        return;
    }

    if (strcmp(cmd, "PING") == 0) {
        handle_ping();

    } else if (strcmp(cmd, "CHECK_HW") == 0) {
        handle_check_hw();

    } else if (strcmp(cmd, "MOTOR") == 0) {
        JsonObject data = doc["data"].as<JsonObject>();
        if (data.isNull()) {
            send_log("MOTOR: missing 'data' object");
            return;
        }
        handle_motor(data);

    } else if (strcmp(cmd, "LED") == 0) {
        JsonObject data = doc["data"].as<JsonObject>();
        if (data.isNull()) {
            send_log("LED: missing 'data' object");
            return;
        }
        handle_led(data);

    } else if (strcmp(cmd, "FSM") == 0) {
        const char* state = doc["state"];
        if (state == nullptr) {
            send_log("FSM: missing 'state' field");
            return;
        }
        handle_fsm(state);

    } else {
        char msg[64];
        snprintf(msg, sizeof(msg), "Unknown cmd: %s", cmd);
        send_log(msg);
    }
}

void protocol_send_event(const char* event) {
    // Gửi FSM event từ ESP32 lên Pi
    // Pi sẽ dispatch event này vào FSM của nó
    // Ví dụ: "EVT_PERSON_DETECTED\n", "EVT_VOICE_CMD\n", "EVT_RESPONSE_DONE\n"
    PI_SERIAL.println(event);
}
