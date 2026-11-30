#include "process_numbers.hpp"

#include <algorithm>
#include <iterator>
#include <ostream>
#include <vector>
#include <istream>

void split_odd_even(std::istream& numbers,
                    std::ostream& odds,
                    std::ostream& evens)
{
    std::vector<int> vals{
        std::istream_iterator<int>{numbers},
        std::istream_iterator<int>{}
    };

    std::sort(vals.begin(), vals.end());

    std::copy_if(vals.begin(), vals.end(),
             std::ostream_iterator<int>{odds, " "},
             [](int x) { return x % 2 != 0; });
odds << '\n';

    std::copy_if(vals.begin(), vals.end(),
             std::ostream_iterator<int>{evens, "\n"},
             [](int x) { return x % 2 == 0; });
}