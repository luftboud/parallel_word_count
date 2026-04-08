#include <boost/locale.hpp>
#include <boost/locale/boundary.hpp>
#include <cwchar>
#include "text_processing.h"


namespace locale = boost::locale;
namespace boundary = locale::boundary;


 size_t get_length(const std::string& s) {
     size_t count = 0;
     auto it = s.begin();

     while (it != s.end()) {
         if (const int word_width = wcwidth(static_cast<wchar_t>(locale::utf::utf_traits<char>::decode(it, s.end()))); word_width > 0) {
             count += word_width;
         }
     }

     return count;
 }


std::unordered_map<std::string, size_t> tokenise_and_count(const std::string& text, const std::locale& loc, size_t& max_l) {
    std::string normalised_text = locale::normalize(text, locale::norm_nfc, loc);
    std::string final_text = locale::fold_case(normalised_text, loc);

    boundary::ssegment_index split_words(boundary::word, final_text.begin(), final_text.end(), loc);
    split_words.rule(boundary::word_letters);

    std::unordered_map<std::string, size_t> freq;
    for (auto ptr = split_words.begin(); ptr != split_words.end(); ++ptr) {
        auto word = ptr->str();
         size_t len = get_length(word);
         max_l = std::max(max_l, len);
        ++freq[std::move(word)];
    }

    return freq;
}