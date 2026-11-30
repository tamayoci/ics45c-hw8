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

void Student::compute_quiz_avg()
{
    if (quiz.empty()) {
        quiz_avg = 0;
        return;
    }

    if (quiz.size() == 1) {
        quiz_avg = quiz[0];
        return;
    }

    int total = std::accumulate(quiz.begin(), quiz.end(), 0);
    int lowest = *std::ranges::min_element(quiz);

    quiz_avg = static_cast<double>(total - lowest) / (quiz.size() - 1);
}

void Student::compute_hw_avg()
{
    if (hw.empty()) {
        hw_avg = 0;
        return;
    }
    int total =
        std::accumulate(hw.begin(),
                        hw.end(),
                        0);
    hw_avg =
        static_cast<double>(total)
        / hw.size();
}
