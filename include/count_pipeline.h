#ifndef LAB7_UNICODE_COUNT_SEQ_H
#define LAB7_UNICODE_COUNT_SEQ_H

#include <atomic>
#include "config.h"

inline std::chrono::high_resolution_clock::time_point get_current_time_fenced(){
    std::atomic_thread_fence(std::memory_order_seq_cst);
    auto res_time = std::chrono::high_resolution_clock::now();
    std::atomic_thread_fence(std::memory_order_seq_cst);
    return res_time;
}

template<class D>
long long to_ms(const D& d){
    return std::chrono::duration_cast<std::chrono::milliseconds>(d).count();
}

struct output_ms_t {
    long long total;
    long long finding;
    long long reading;
    long long writing;
};

output_ms_t count_pipeline(const config_t& cfg);

#endif //LAB7_UNICODE_COUNT_SEQ_H
