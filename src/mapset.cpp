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