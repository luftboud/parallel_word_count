// This is a personal academic project. Dear PVS-Studio, please check it.
// PVS-Studio Static Code Analyzer for C, C++, C#, and Java: http://www.viva64.com
#include <fstream>
#include <filesystem>
#include <iostream>

#include "options_parser.h"
#include "errors.h"

namespace po = boost::program_options;


static std::string strip_quotes(const std::string& s) {
    if (s.size() >= 2 && s.front() == '"' && s.back() == '"') {
        return s.substr(1, s.size() - 2);
    }
    return s;
}

command_line_options_t::command_line_options_t() {
    opt_conf.add_options()
            ("help,h",
             "Show help message")
            ("file", po::value<std::string>(), "Path to config file");
    ;

    cfg_file.add_options()
            ("indir",  po::value<std::string>(&config.indir)->required(), "Input directory")
            ("out_by_a",  po::value<std::string>(&config.out_by_a)->required(), "Output file sorted alphabetically")
            ("out_by_n",  po::value<std::string>(&config.out_by_n)->required(), "Output file sorted numerically")
            ("indexing_extensions",  po::value<std::vector<std::string>>(&config.indexing_extensions)
                    ->composing()
                    ->required(),
                    "Extensions of files")
            ("archives_extensions",  po::value<std::vector<std::string>>(&config.archives_extensions)
                    ->composing()
                    ->required(),
                    "Extensions of archives")
            ("max_file_size",  po::value<size_t >(&config.max_file_size)->required(), "Max file size")
            ("indexing_threads",  po::value<size_t >(&config.indexing_threads)->required(), "Number of indexing threads")
            ("merging_threads",  po::value<size_t >(&config.merging_threads)->required(), "Number of merging threads")
            ("filenames_queue_size",  po::value<size_t >(&config.filenames_queue_size)->required(), "Max filenames queue size")
            ("raw_files_queue_size",  po::value<size_t >(&config.raw_files_queue_size)->required(), "Max raw files queue size")
            ("dictionaries_queue_size",  po::value<size_t >(&config.dictionaries_queue_size)->required(), "Max dictionaries queue size")
            ;

    pos.add("file", 1);
}

command_line_options_t::command_line_options_t(int ac, char **av):
        command_line_options_t() // Delegate constructor
{
    parse(ac, av);
}

void command_line_options_t::parse(int ac, char **av) {
    try {
        po::parsed_options parsed = po::command_line_parser(ac, av).options(opt_conf)
                .positional(pos).allow_unregistered().run();
        po::store(parsed, var_map);
        po::notify(var_map);

        if (var_map.count("help")) {
            std::cout << opt_conf << "\n";
            std::exit(EXIT_SUCCESS);
        }

        if (!var_map.count("file")) throw invalid_arguments_error("Not enough arguments");

        po::variables_map cfg_vm;
        std::ifstream cfg(var_map["file"].as<std::string>());

        if (!cfg.is_open()) throw config_open_error("Cannot open cfg file.");

        po::store(po::parse_config_file(cfg, cfg_file, true), cfg_vm);
        po::notify(cfg_vm);


        config.indir = strip_quotes(config.indir);
        config.out_by_a = strip_quotes(config.out_by_a);
        config.out_by_n = strip_quotes(config.out_by_n);

        assert_directory_exists(config.indir);

    } catch (const config_open_error& e) {
        throw;
    } catch (const cannot_open_input_error& e) {
        throw;
    } catch (const invalid_arguments_error& e) {
        throw;
    } catch (const po::reading_file& e) {
        throw invalid_config_error("Cannot read config file");
    } catch (const po::error& e) {
        throw invalid_config_error(std::string("Config parse error: ") + e.what());
    } catch (std::exception &ex) {
        throw OptionsParseException(ex.what()); // Convert to our error type
    }
}

void assert_directory_exists(const std::string &path) {
    namespace fs = std::filesystem;
    fs::path p(path);

    if (!fs::exists(p)) {
        throw cannot_open_input_error("Directory does not exist");
    }

    if (!fs::is_directory(p)) {
        throw cannot_open_input_error("Path is not a directory");
    }
}