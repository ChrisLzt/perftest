#ifndef HEAT_WRAPPER_H
#define HEAT_WRAPPER_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

// 1. 定义一个不透明指针 (Opaque Pointer)
// C 语言不需要知道它里面是类，只知道它是个指针
typedef void* heat_handle_t;

// 2. 创建实例的 C 接口
heat_handle_t heat_create();

// 3. 销毁实例的 C 接口
void heat_destroy(heat_handle_t handle);

// 4. 功能函数的 C 接口
int heat_predict(heat_handle_t handle, uint64_t offset, uint64_t len, int count_stats);
double heat_accu(heat_handle_t handle);

#ifdef __cplusplus
}
#endif

#endif