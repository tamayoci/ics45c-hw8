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