#include "mapset.hpp"

#include <algorithm>
#include <cctype>
#include <iterator>
#include <ostream>
#include <istream>

std::string to_lowercase(const std::string& str)
{
    std::string result = str;

    std::transform(result.begin(),
                   result.end(),
                   result.begin(),
                   ::tolower);

    return result;
}

std::set<std::string> load_stopwords(std::istream& stopwords)
{
    std::set<std::string> result;

    std::transform(std::istream_iterator<std::string>{stopwords},
                   std::istream_iterator<std::string>{},
                   std::inserter(result, result.begin()),
                   to_lowercase);

    return result;
}

std::map<std::string, int> count_words(std::istream& document,
                                       const std::set<std::string>& stopwords)
{
    std::map<std::string, int> word_counts;

    std::for_each(std::istream_iterator<std::string>{document},
                  std::istream_iterator<std::string>{},
                  [&](const std::string& word) {
                      std::string lower = to_lowercase(word);

                      if (!stopwords.contains(lower)) {
                          ++word_counts[lower];
                      }
                  });

    return word_counts;
}

void output_word_counts(const std::map<std::string, int>& word_counts,
                        std::ostream& output)
{
    std::for_each(word_counts.begin(),
                  word_counts.end(),
                  [&](const auto& pair) {
                      output << pair.first
                             << ' '
                             << pair.second
                             << '\n';
                  });
}
