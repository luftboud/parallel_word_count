#include <thread>
#include <fstream>
#include <boost/locale.hpp>
#include "raw_file.h"
#include "count_pipeline.h"
#include "file_iterator.h"
#include "text_processing.h"
#include "helper_functions.h"
#include "threads_queue.h"
#include "threads_merger.h"
#include "read_files.h"
#include "worker.h"

void write_file(const std::string& outfile,
               std::unordered_map<std::string, size_t>& freq,
               const std::vector<std::string>& words_in_order,
               const size_t& max_length) {
    std::ofstream output(outfile);
    if (!output.is_open()) {
        throw std::runtime_error("Cannot open output file");
    }

    for (const auto& w : words_in_order) {
        size_t len = get_length(w);
        size_t padding = (max_length >= len ? max_length - len : 0) + 4;

        output << w
               << std::string(padding, ' ')
               << ": "
               << freq.at(w)
               << '\n';
    }
}


output_ms_t count_pipeline(const config_t& cfg) {
    auto start = get_current_time_fenced();
    output_ms_t outputMs{};

    ThreadsQueue<std::filesystem::path> filenames_queue{cfg.filenames_queue_size};

    std::thread enumerator([&cfg, &filenames_queue, &outputMs](){
        auto start_finding = get_current_time_fenced();

        file_iterator(cfg, filenames_queue);

        auto end_finding = get_current_time_fenced();
        outputMs.finding = to_ms(end_finding-start_finding);
    });

    ThreadsQueue<RawFileTask> raw_files_queue{cfg.raw_files_queue_size};

    std::thread reader([&cfg, &filenames_queue, &raw_files_queue, &outputMs]() {
        auto start_reading = get_current_time_fenced();

        read_files(cfg, filenames_queue, raw_files_queue);

        auto end_reading = get_current_time_fenced();
        outputMs.reading = to_ms(end_reading-start_reading);
    });

    boost::locale::generator gen;
    boost::locale::localization_backend_manager lbm = boost::locale::localization_backend_manager::global();
    lbm.select("icu");
    std::locale loc = gen("en_US.UTF-8");

    ThreadsQueue<std::unordered_map<std::string, size_t>> dictionaries_queue{cfg.dictionaries_queue_size};
    std::vector<std::thread> workers;
    workers.reserve(cfg.indexing_threads);

    std::atomic<size_t> global_max;

    for (size_t i = 0; i < cfg.indexing_threads; ++i){
        workers.emplace_back(unarchive_parse_index, std::ref(cfg), std::ref(raw_files_queue),
                             std::ref(dictionaries_queue), std::ref(loc), std::ref(global_max));
    }

    std::vector<std::thread> mergers;
    mergers.reserve(cfg.merging_threads);

    for (size_t i = 0; i < cfg.merging_threads; ++i) {
        mergers.emplace_back(threads_merger, std::ref(dictionaries_queue));
    }

    enumerator.join();
    reader.join();
    for (auto& t : workers){
        t.join();
    }
    dictionaries_queue.close_input();
    for (auto& t : mergers){
        t.join();
    }
    dictionaries_queue.close();
    std::unordered_map<std::string , size_t > final_map;
    bool final_ok = dictionaries_queue.try_deque_final(final_map);
    if (!final_ok) {
        final_map = {};

    }

    std::vector<std::string> keys_a;
    keys_a.reserve(final_map.size());

    for (const auto& [k, v] : final_map)
        keys_a.push_back(k);

    std::sort(keys_a.begin(), keys_a.end());
    std::vector<std::string> keys_n = keys_a;

    std::sort(keys_n.begin(), keys_n.end(),
              [&](const std::string& a, const std::string& b) {

                  const size_t va = final_map.find(a)->second;
                  const size_t vb = final_map.find(b)->second;

                  if (va != vb)
                      return va > vb;

                  return a < b;
              }
    );

    auto start_writing = get_current_time_fenced();
    write_file(cfg.out_by_a, final_map, keys_a, global_max);
    write_file(cfg.out_by_n, final_map, keys_n, global_max);

    auto end = get_current_time_fenced();
    outputMs.writing = to_ms(end - start_writing);
    outputMs.total = to_ms(end - start);

    return outputMs;
}