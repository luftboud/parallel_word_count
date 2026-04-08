#ifndef LAB7_UNICODE_ERRORS_H
#define LAB7_UNICODE_ERRORS_H

#include <stdexcept>
#include <string>
#include <source_location>

struct error : std::runtime_error {
    explicit error(
            const std::string& msg,
            std::source_location loc = std::source_location::current()
    )
            : std::runtime_error(format(msg, loc)) {}

private:
    static std::string format(const std::string& msg, const std::source_location& loc) {
        return std::string(loc.function_name()) + " - " + msg;
    }
};

// exit code 1 — invalid command line arguments count
struct invalid_arguments_error : error {
    explicit invalid_arguments_error(const std::string& msg,
                                     std::source_location loc = std::source_location::current())
            : error(msg, loc) {}
};

// exit code 3 — failed to open config file
struct config_open_error : error {
    explicit config_open_error(const std::string& msg,
                               std::source_location loc = std::source_location::current())
            : error(msg, loc) {}
};

// exit code 4 — config read / cannot open output file
struct invalid_output_file_error : error {
    explicit invalid_output_file_error(const std::string& msg,
                                       std::source_location loc = std::source_location::current())
            : error(msg, loc) {}
};

// exit code 5 — config read / content error
struct invalid_config_error : error {
    explicit invalid_config_error(const std::string& msg,
                                  std::source_location loc = std::source_location::current())
            : error(msg, loc) {}
};

// exit code 26 — config read / content error
struct cannot_open_input_error : error {
    explicit cannot_open_input_error(const std::string& msg,
                                     std::source_location loc = std::source_location::current())
            : error(msg, loc) {}
};

#endif //LAB7_UNICODE_ERRORS_H