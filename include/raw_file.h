#ifndef LAB8_UNICODE_RAW_FILE_H
#define LAB8_UNICODE_RAW_FILE_H

#include <filesystem>
#include <string>
#include <optional>

enum class FileMode {
    Text,
    Archive
};

struct RawFileTask {
    std::optional<std::filesystem::path> archive_path;
    std::optional<std::string> file_content;
    FileMode mode = FileMode::Text;
};

#endif //LAB8_UNICODE_RAW_FILE_H
