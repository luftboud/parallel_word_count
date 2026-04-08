#include "file_iterator.h"
#include "helper_functions.h"
#include <filesystem>
#include "config.h"

void file_iterator(const config_t& cfg, ThreadsQueue<std::filesystem::path>& filenames_queue){
    std::filesystem::path directory = cfg.indir;

    for (const auto& file: std::filesystem::recursive_directory_iterator(directory)) {
        std::filesystem::path currFilePath = file.path();
        auto currExtension = currFilePath.extension();

        bool indexingExtensions = checkExtension(cfg.indexing_extensions, currExtension);
        bool archivesExtensions = checkExtension(cfg.archives_extensions, currExtension);

        if (!indexingExtensions && !archivesExtensions)
            continue;

        auto fileSize = file.file_size();
        if (!file.is_regular_file() || !(0 < fileSize && fileSize < cfg.max_file_size))
            continue;

        filenames_queue.enque(std::move(currFilePath));
    }
    filenames_queue.close();
}