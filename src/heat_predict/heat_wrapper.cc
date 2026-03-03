#include "heat_wrapper.h"
#include "heat_predictor.h" // 包含你的 C++ 类

extern "C" {

heat_handle_t heat_create() {
    return new HeatPredictor(); // new 一个 C++ 对象，返回 void*
}

void heat_destroy(heat_handle_t handle) {
    delete static_cast<HeatPredictor*>(handle);
}

int heat_predict(heat_handle_t handle, uint64_t offset, uint64_t len, int count_stats) {
    // 把 void* 转回 C++ 对象指针并调用方法
    uint64_t cnt = ++static_cast<HeatPredictor*>(handle)->n_instr;
    return static_cast<HeatPredictor*>(handle)->predict(cnt, 0, len, offset, count_stats);
}

double heat_accu(heat_handle_t handle) {
    return static_cast<HeatPredictor*>(handle)->get_accu();
}

}