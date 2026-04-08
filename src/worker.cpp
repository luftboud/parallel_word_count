#include "worker.h"
#include "text_processing.h"
#include "helper_functions.h"

#include <archive.h>
#include <archive_entry.h>
#include <fstream>
#include <unordered_map>

void unarchive_parse_index(const config_t& cfg,
                           ThreadsQueue<RawFileTask>& raw_tasks,
                           ThreadsQueue<std::unordered_map<std::string, size_t>>& dictionaries_queue,
                           const std::locale& loc,
                           std::atomic<size_t>& global_max) {
    RawFileTask task;
    size_t local_max = 0;
    while (true) {
        auto queue_open = raw_tasks.deque(task);

        if (!queue_open) {
            break;
        }

        if (task.mode == FileMode::Text) {
            auto res = tokenise_and_count(task.file_content->data(), loc, local_max);
            dictionaries_queue.enque(std::move(res));
            continue;
        }

        auto currExtension = task.archive_path->extension();

        archive *curr_archive = archive_read_new();
        archive_entry *archive_entry;
        archive_read_support_filter_all(curr_archive);

        archive_read_support_format_all(curr_archive);
        archive_read_open_filename(curr_archive, task.archive_path->string().c_str(), 32768);

        while (archive_read_next_header(curr_archive, &archive_entry) == ARCHIVE_OK) {
            size_t currSize = archive_entry_size(archive_entry);

            const char* currFilePathArc = archive_entry_pathname(archive_entry);
            std::filesystem::path currPathArcSystem(currFilePathArc);

            bool innerIndexingExtension = checkExtension(cfg.indexing_extensions, currPathArcSystem.extension());

            if (!innerIndexingExtension || !(0 < currSize && currSize < cfg.max_file_size)) {
                archive_read_data_skip(curr_archive);
                continue;
            }

            std::string file_content(currSize, '\0');
            if (archive_read_data(curr_archive, file_content.data(), currSize) == currSize) {
                std::unordered_map<std::string, size_t> local_map = tokenise_and_count(file_content, loc, local_max);
                dictionaries_queue.enque(std::move(local_map));
            }
        }

        archive_read_close(curr_archive);
        archive_read_free(curr_archive);

    }
    update_max(global_max, local_max);
}