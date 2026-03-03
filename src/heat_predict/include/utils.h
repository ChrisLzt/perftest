#ifndef UTILS_H
#define UTILS_H

#include <algorithm>
#include <cmath>
#include <iterator>
#include <limits>
#include <random>
#include <unordered_map>
#include <vector>
#include <stdexcept>
#include "GaussianSplitter.h"

inline double sum(const std::unordered_map<int, double>& x) {
    double res = 0.0;
    for (const auto& kv : x) {
        res += kv.second;
    }
    return res;
}

inline double max_value(const std::unordered_map<int, double>& x) {
    if (x.empty()) {
        throw std::invalid_argument("max_value on empty map");
    }
    return std::max_element(x.begin(), x.end(), [](const auto& a, const auto& b) { return a.second < b.second;})->second;
}

inline size_t max_index(const std::vector<double>& x) {
    return std::distance(x.begin(), std::max_element(x.begin(), x.end()));
}

inline int poisson(int lambda, std::mt19937 *gen) {
    static std::poisson_distribution<> dis(lambda);
    return dis(*gen, std::poisson_distribution<>::param_type(lambda));
    // std::poisson_distribution<> dis(lambda);
    // return dis(*gen);
}

template <int num_features, int num_labels>
void do_naive_bayes_prediction(std::vector<double>& votes, const std::vector<double>& x, 
    const std::unordered_map<int, double>& observed_class_distribution, 
    const std::vector<GaussianSplitter<num_features, num_labels>*>& splitters) {

    if (votes.empty()) return;

    const double log_zero = -std::numeric_limits<double>::infinity();
    std::fill(votes.begin(), votes.end(), log_zero);

    double total_weight = sum(observed_class_distribution);
    if (total_weight <= 0) return;

    for (const auto &kv : observed_class_distribution) {
        if (kv.second <= 0.0) continue;
        auto [label, weight] = kv;

        votes[label] = std::log(weight / total_weight);

        for (size_t i = 0; i < splitters.size(); ++i) {
            if (splitters[i] == nullptr) continue;

            double prob = splitters[i]->cond_proba(x[i], label);
            if (prob > 0.0) {
                votes[label] += std::log(prob);
            } else {
                votes[label] = log_zero;
                break;
            }
        }
    }

    double max_ll = *std::max_element(votes.begin(), votes.end());

    if (max_ll == log_zero) {
        std::fill(votes.begin(), votes.end(), 1.0 / votes.size());
        return;
    }

    double lse = 0.0;
    for (double d : votes) {
        if (d > log_zero) {
            lse += std::exp(d - max_ll);
        }
    }
    lse = max_ll + std::log(lse);

    for (size_t i = 0; i < votes.size(); ++i) {
        votes[i] = votes[i] > log_zero ? std::exp(votes[i] - lse) : 0.0;
    }
}

inline void normalize_values_in_dict(std::vector<double>& res_dict, const std::unordered_map<int, double>& dictionary, 
    double factor=0.0, bool raise_error=false) {
    if (factor == 0.0) {
        factor = sum(dictionary);
    }
    if (factor == 0.0) {
        if (raise_error)
            throw std::runtime_error("Can not normalize, normalization factor is 0");
        for (auto &kv : dictionary) {
            res_dict[kv.first] = kv.second;
        }
    } else {
        for (auto &kv : dictionary) {
            res_dict[kv.first] = kv.second / factor;
        }
    }
}

# endif