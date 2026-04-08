#ifndef LAB8_UNICODE_QUEUE_H
#define LAB8_UNICODE_QUEUE_H

#include <string>
#include <filesystem>
#include <unordered_map>

#include "config.h"
#include "threads_queue.h"
#include "raw_file.h"


inline void update_max(std::atomic<size_t>& global_max, size_t local_max) {
    size_t current = global_max.load(std::memory_order_relaxed);

    while (current < local_max &&
           !global_max.compare_exchange_weak(current, local_max,
                                             std::memory_order_relaxed,
                                             std::memory_order_relaxed)) {
    }
}

void unarchive_parse_index(const config_t& cfg,
                          ThreadsQueue<RawFileTask>& raw_tasks,
                          ThreadsQueue<std::unordered_map<std::string, size_t>>& dictionaries_queue,
                          const std::locale& loc,
                          std::atomic<size_t>& global_max);

#endif //LAB8_UNICODE_QUEUE_H