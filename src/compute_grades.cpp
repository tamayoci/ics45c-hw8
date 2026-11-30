#include "compute_grades.hpp"

#include <algorithm>
#include <iomanip>
#include <iterator>
#include <numeric>
#include <sstream>
#include <stdexcept>
#include <cmath>

void Student::validate() const
{
    auto valid = [](int x) {
        return x >= 0 && x <= 100;
    };

    auto check = [&](int x) {
        if (!valid(x)) {
            throw std::domain_error{
                "Error: invalid percentage " + std::to_string(x)
            };
        }
    };

    std::ranges::for_each(quiz, check);
    std::ranges::for_each(hw, check);

    check(final_score);
}