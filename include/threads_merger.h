#ifndef LAB8_UNICODE_THREADS_MERGER_H
#define LAB8_UNICODE_THREADS_MERGER_H
#include <unordered_map>
#include "threads_queue.h"
#include "helper_functions.h"

inline void threads_merger(ThreadsQueue<std::unordered_map<std::string, std::size_t>>& res_queue){
        std::unordered_map<std::string, std::size_t> first_dictionary, second_dictionary;
        
        while (res_queue.deque_two_for_merge(first_dictionary, second_dictionary)) {
                merge_maps(first_dictionary, second_dictionary);
                res_queue.enque_back(std::move(first_dictionary));
        }
}

#endif //LAB8_UNICODE_THREADS_MERGER_H