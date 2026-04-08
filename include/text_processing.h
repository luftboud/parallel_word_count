#ifndef LAB7_UNICODE_TEXT_PROCESSING_H
#define LAB7_UNICODE_TEXT_PROCESSING_H

#include <string>
#include <unordered_map>
#include <boost/locale/encoding_utf.hpp>

size_t get_length(const std::string& s);

std::unordered_map<std::string, size_t> tokenise_and_count(const std::string& text, const std::locale& loc, size_t& max_l);

#endif //LAB7_UNICODE_TEXT_PROCESSING_H
