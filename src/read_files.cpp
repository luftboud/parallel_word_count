#include <filesystem>
#include <archive.h>
#include <archive_entry.h>
#include <fstream>
#include <iostream>
#include <vector>
#include "read_files.h"
#include "helper_functions.h"


void read_files(const config_t& cfg,
                ThreadsQueue<std::filesystem::path>& filenames_queue,
                ThreadsQueue<RawFileTask>& raw_files_queue){

    std::filesystem::path file_path;
    while (true){
        bool queue_open = filenames_queue.deque(file_path);

        if (!queue_open){
            break;
        }

        auto currExtension = file_path.extension();
        bool indexingExtensions = checkExtension(cfg.indexing_extensions, currExtension);
        bool archivesExtensions = checkExtension(cfg.archives_extensions, currExtension);

        if (indexingExtensions) {
            std::ifstream fileContent(file_path, std::ios::binary | std::ios::ate);
            std::streamsize size = fileContent.tellg();
            fileContent.seekg(0, std::ios::beg);

            std::string file_content(size, '\0');
            fileContent.read(file_content.data(), size);

            RawFileTask task{};
            task.file_content = std::move(file_content);
            task.mode = FileMode::Text;
            raw_files_queue.enque(std::move(task));

        } else if (archivesExtensions) {
            RawFileTask task{};
            task.archive_path = std::move(file_path);
            task.mode = FileMode::Archive;
            raw_files_queue.enque(std::move(task));
        }
    }
    raw_files_queue.close();
}