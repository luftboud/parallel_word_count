#ifndef LAB8_UNICODE_HELPER_FUNCTIONS_H
#define LAB8_UNICODE_HELPER_FUNCTIONS_H

#include <unordered_map>
#include <string> 

inline void merge_maps(
        std::unordered_map<std::string, size_t>& target,
        const std::unordered_map<std::string, size_t>& other
) {
    for (const auto& [key, value] : other) {
        target[key] += value;
    }
}

inline bool checkExtension(const std::vector<std::string>& extensions, const std::filesystem::path& extension){
    const std::string extensionStr = extension.string();
    for (const auto& ext : extensions) {
        if (ext == extensionStr) {
            return true;
        }
    }
    return false;
}

#endif //LAB8_UNICODE_HELPER_FUNCTIONS_H