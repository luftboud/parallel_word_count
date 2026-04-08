#ifndef LAB8_UNICODE_READ_FILES_H
#define LAB8_UNICODE_READ_FILES_H

#include <filesystem>
#include <string>
#include <vector>
#include "config.h"
#include "threads_queue.h"
#include "raw_file.h"

void read_files(const config_t& cfg,
                ThreadsQueue<std::filesystem::path>& filenames_queue,
                ThreadsQueue<RawFileTask>& raw_files_queue);

#endif //LAB8_UNICODE_READ_FILES_H
