#ifndef FILE_ITERATOR_H
#define FILE_ITERATOR_H
#include <filesystem>
#include <string>
#include <vector>
#include "config.h"
#include "threads_queue.h"

struct readFile {
    std::filesystem::path path;
    std::string fileData;

    readFile(std::filesystem::path currFilePath, std::string currFileData)
        : path(std::move(currFilePath)), fileData(std::move(currFileData))
    {}
};

void file_iterator(const config_t& cfg, ThreadsQueue<std::filesystem::path>& filenames_queue);

#endif //FILE_ITERATOR_H