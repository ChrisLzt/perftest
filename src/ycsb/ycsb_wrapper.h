#ifndef YCSB_WRAPPER_H
#define YCSB_WRAPPER_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

// 定义不透明句柄
typedef void* ycsb_handle_t;

/**
 * 创建 YCSB 生成器
 * @param total_items      数据总项数 (例如: 内存大小 / 块大小)
 * @param zipfian_const    偏斜度 (0.99 = 标准YCSB高热点，0.0 = 均匀分布)
 * @param seed             随机种子 (传 0 则使用随机种子)
 */
ycsb_handle_t ycsb_create(uint64_t total_items, double zipfian_const, uint64_t seed);

/**
 * 获取下一个访问的 Item ID
 * @return 范围在 [0, total_items - 1] 之间的整数
 */
uint64_t ycsb_next(ycsb_handle_t handle);

/**
 * 销毁生成器
 */
void ycsb_destroy(ycsb_handle_t handle);

#ifdef __cplusplus
}
#endif

#endif // YCSB_WRAPPER_H