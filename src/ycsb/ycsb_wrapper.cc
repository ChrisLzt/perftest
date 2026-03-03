#include "ycsb_wrapper.h"
#include <cmath>
#include <cstdio>
#include <random>
#include <vector>
#include <algorithm>

// ==========================================
// 核心类：Zipfian Generator
// ==========================================
class ZipfianGenerator {
public:
    ZipfianGenerator(uint64_t items, double zipfian_const, uint64_t seed_val)
        : num_items(items), base(0), theta(zipfian_const), zeta_n(0), n_for_zeta(0)
    {
        if (seed_val == 0) {
            std::random_device rd;
            seed_val = rd();
        }
        rng.seed(seed_val);
        
        // YCSB 标准参数
        zeta_2_theta = zeta(2, theta);
        alpha = 1.0 / (1.0 - theta);
        
        // 计算 Zeta(N)
        zeta_n = zeta(num_items, theta);
        n_for_zeta = num_items;
        
        eta = (1 - std::pow(2.0 / num_items, 1 - theta)) / (1 - zeta_2_theta / zeta_n);
    }

    uint64_t next() {
        // 1. 生成 Zipfian 分布的 ID
        double u = std::generate_canonical<double, std::numeric_limits<double>::digits>(rng);
        double uz = u * zeta_n;
        uint64_t ret;

        if (uz < 1.0) {
            ret = 0;
        } else if (uz < 1.0 + std::pow(0.5, theta)) {
            ret = 1;
        } else {
            ret = (uint64_t)((num_items) * std::pow(eta * u - eta + 1, alpha));
        }

        // 2. Scramble (打散)
        // 为了防止热点全部集中在头部 0,1,2...，我们需要哈希一下
        // 使用 FNV hash 思想简单打散
        uint64_t scrambled = fnv_hash64(ret) % num_items;

        return scrambled;
    }

private:
    uint64_t num_items;
    uint64_t base;
    double theta;
    double zeta_n;
    double eta;
    double alpha;
    double zeta_2_theta;
    uint64_t n_for_zeta;
    std::mt19937_64 rng;

    // 计算 Zeta 函数
    double zeta(uint64_t n, double theta_val) {
        double sum = 0;
        for (uint64_t i = 0; i < n; i++) {
            sum += 1.0 / std::pow(i + 1, theta_val);
        }
        return sum;
    }

    // 简单的哈希函数用于打散
    uint64_t fnv_hash64(uint64_t val) {
        uint64_t hash = 14695981039346656037ULL;
        const char* p = (const char*)&val;
        for (size_t i = 0; i < sizeof(uint64_t); ++i) {
            hash ^= (uint64_t)(p[i]);
            hash *= 1099511628211ULL;
        }
        return hash;
    }
};

// ==========================================
// C 接口导出
// ==========================================
extern "C" {

ycsb_handle_t ycsb_create(uint64_t total_items, double zipfian_const, uint64_t seed) {
    // 保护：防止 item 为 0
    if (total_items < 1) total_items = 1;
    return new ZipfianGenerator(total_items, zipfian_const, seed);
}

uint64_t ycsb_next(ycsb_handle_t handle) {
    return static_cast<ZipfianGenerator*>(handle)->next();
}

void ycsb_destroy(ycsb_handle_t handle) {
    delete static_cast<ZipfianGenerator*>(handle);
}

}