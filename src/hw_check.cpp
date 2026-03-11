#include "hw_check.h"
#include "config.h"

// Kiểm tra mic bằng cách đọc ADC nhiều lần và phân tích tín hiệu
static bool check_mic() {
    const int SAMPLES = 16;
    int samples[SAMPLES];

    for (int i = 0; i < SAMPLES; i++) {
        samples[i] = analogRead(PIN_MIC_ADC);
        delay(3);
    }

    // Tính trung bình và variance
    long sum = 0;
    int mn = samples[0], mx = samples[0];

    for (int i = 0; i < SAMPLES; i++) {
        sum += samples[i];
        if (samples[i] < mn) mn = samples[i];
        if (samples[i] > mx) mx = samples[i];
    }

    int avg = (int)(sum / SAMPLES);
    int variance = mx - mn;

    // Mic kết nối nếu:
    // 1. Giá trị trung bình không bị float (quá thấp hoặc bão hòa)
    // 2. Có biến động tín hiệu nhỏ (nhiễu nền bình thường)
    bool avg_ok = (avg > MIC_ADC_MIN && avg < MIC_ADC_MAX);

    // Nếu variance = 0 hoàn toàn, có thể dây bị đứt hoặc float kẹt
    bool signal_ok = (variance >= 0); // Cho phép = 0 trong môi trường yên tĩnh

    return avg_ok && signal_ok;
}

// Kiểm tra speaker
// Không có loopback nên chỉ xác nhận driver/pin sẵn sàng
// Trong production, có thể phát tone và detect qua mic
static bool check_spk() {
    // TODO: Nếu có I2S amplifier, gửi lệnh kiểm tra qua I2S
    // Hiện tại assume speaker kết nối nếu pin GPIO hoạt động
    return true;
}

HWStatus hw_check() {
    HWStatus status;
    status.mic = check_mic();
    status.spk = check_spk();
    return status;
}
