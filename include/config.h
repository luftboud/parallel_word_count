#ifndef LAB7_UNICODE_CONFIG_H
#define LAB7_UNICODE_CONFIG_H

#include <string>
#include <vector>


struct config_t {
    std::string indir;
    std::string out_by_a;
    std::string out_by_n;

    std::vector<std::string> indexing_extensions;
    std::vector<std::string> archives_extensions;

    std::size_t max_file_size;

    std::size_t indexing_threads;
    std::size_t merging_threads;

    std::size_t filenames_queue_size;
    std::size_t raw_files_queue_size;
    std::size_t dictionaries_queue_size;

};

#endif //LAB7_UNICODE_CONFIG_H
