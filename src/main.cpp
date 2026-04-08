// This is a personal academic project. Dear PVS-Studio, please check it.
// PVS-Studio Static Code Analyzer for C, C++, C#, and Java: http://www.viva64.com

#include <iostream>

#include "options_parser.h"
#include "errors.h"
#include "config.h"
#include "count_pipeline.h"


enum errors {
    OK = 0,
    NOT_ENOUGH_ARGS,
    CANNOT_OPEN_CFG_FILE = 3,
    CANNOT_OPEN_OUTPUT_FILE,
    ERROR_READING_CONFIG,
    ERROR_WRITING_OUTPUT_FILE,
    WRONG_INPUT_FILE = 26
};

int main(int argc, char* argv[]) {
    std::optional<command_line_options_t> command_line_options;

    try {
        command_line_options.emplace(argc, argv);
    } catch (const invalid_arguments_error& e) {
        std::cerr << e.what() << std::endl;
        return NOT_ENOUGH_ARGS;
    } catch (const config_open_error& e) {
        std::cerr << e.what() << std::endl;
        return CANNOT_OPEN_CFG_FILE;
    } catch (const invalid_config_error& e) {
        std::cerr << e.what() << std::endl;
        return ERROR_READING_CONFIG;
    } catch (const cannot_open_input_error& e) {
        std::cerr << e.what() << std::endl;
        return WRONG_INPUT_FILE;
    }

    const config_t cfg = command_line_options->get_config();
    output_ms_t computation{};

    try {
        computation = count_pipeline(cfg);
    } catch (const std::runtime_error& e) {
        std::cerr << e.what() << std::endl;
        return CANNOT_OPEN_OUTPUT_FILE;
    } catch (const std::exception& e) {
        std::cerr << e.what() << std::endl;
        return ERROR_WRITING_OUTPUT_FILE;
    }

    std::cout << "Total=" << computation.total << std::endl;
    std::cout << "Finding=" << computation.finding << std::endl;
    std::cout << "Reading=" << computation.reading << std::endl;
    std::cout << "Writing=" << computation.writing << std::endl;

    return OK;
}
