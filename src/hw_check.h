#pragma once
#include <Arduino.h>

struct HWStatus {
    bool mic;
    bool spk;
};

// Kiểm tra phần cứng mic và speaker
// Trả về struct HWStatus với kết quả từng thiết bị
HWStatus hw_check();
