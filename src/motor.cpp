#include "motor.h"
#include "config.h"
#include <ESP32Servo.h>

static Servo srv_neck_yaw;
static Servo srv_neck_pitch;
static Servo srv_jaw;
static Servo srv_eyelid;
static Servo srv_eye_h;
static Servo srv_eye_v;

// Map góc từ phạm vi [min_a, max_a] → servo degrees [0, 180]
static int angle_to_servo(int angle, int min_a, int max_a) {
    angle = constrain(angle, min_a, max_a);
    return map(angle, min_a, max_a, 0, 180);
}

void motor_init() {
    // ESP32Servo yêu cầu cấp phát hardware timer
    ESP32PWM::allocateTimer(0);
    ESP32PWM::allocateTimer(1);
    ESP32PWM::allocateTimer(2);
    ESP32PWM::allocateTimer(3);

    srv_neck_yaw.setPeriodHertz(50);
    srv_neck_pitch.setPeriodHertz(50);
    srv_jaw.setPeriodHertz(50);
    srv_eyelid.setPeriodHertz(50);
    srv_eye_h.setPeriodHertz(50);
    srv_eye_v.setPeriodHertz(50);

    srv_neck_yaw.attach(PIN_NECK_YAW,   SERVO_MIN_US, SERVO_MAX_US);
    srv_neck_pitch.attach(PIN_NECK_PITCH, SERVO_MIN_US, SERVO_MAX_US);
    srv_jaw.attach(PIN_JAW,             SERVO_MIN_US, SERVO_MAX_US);
    srv_eyelid.attach(PIN_EYELID,       SERVO_MIN_US, SERVO_MAX_US);
    srv_eye_h.attach(PIN_EYE_H,         SERVO_MIN_US, SERVO_MAX_US);
    srv_eye_v.attach(PIN_EYE_V,         SERVO_MIN_US, SERVO_MAX_US);

    motor_center();
}

void motor_set(int neck_yaw, int neck_pitch, int jaw,
               int eyelid, int eye_h, int eye_v) {
    srv_neck_yaw.write(angle_to_servo(neck_yaw,   NECK_YAW_MIN,   NECK_YAW_MAX));
    srv_neck_pitch.write(angle_to_servo(neck_pitch, NECK_PITCH_MIN, NECK_PITCH_MAX));
    srv_jaw.write(angle_to_servo(jaw,              JAW_MIN,         JAW_MAX));
    srv_eyelid.write(angle_to_servo(eyelid,        EYELID_MIN,      EYELID_MAX));
    srv_eye_h.write(angle_to_servo(eye_h,          EYE_H_MIN,       EYE_H_MAX));
    srv_eye_v.write(angle_to_servo(eye_v,          EYE_V_MIN,       EYE_V_MAX));
}

void motor_center() {
    // neck_yaw=0, neck_pitch=0: nhìn thẳng
    // jaw=0: miệng đóng
    // eyelid=0: mắt mở hoàn toàn
    // eye_h=0, eye_v=0: nhìn thẳng
    motor_set(0, 0, 0, 0, 0, 0);
}
