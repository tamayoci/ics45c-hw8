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

void Student::compute_course_score()
{
    course_score =
        std::round(
            quiz_avg * 0.4
            + hw_avg * 0.3
            + final_score * 0.3
        );

    if (course_score >= 97) course_grade = "A+";
    else if (course_score >= 93) course_grade = "A";
    else if (course_score >= 90) course_grade = "A-";
    else if (course_score >= 87) course_grade = "B+";
    else if (course_score >= 83) course_grade = "B";
    else if (course_score >= 80) course_grade = "B-";
    else if (course_score >= 77) course_grade = "C+";
    else if (course_score >= 73) course_grade = "C";
    else if (course_score >= 70) course_grade = "C-";
    else if (course_score >= 67) course_grade = "D+";
    else if (course_score >= 63) course_grade = "D";
    else if (course_score >= 60) course_grade = "D-";
    else course_grade = "F";
}

void Student::compute_grade()
{
    compute_quiz_avg();
    compute_hw_avg();
    compute_course_score();
}

std::strong_ordering Student::operator<=>(const Student& other) const
{
    if (last_name == other.last_name) {
        return first_name <=> other.first_name;
    }

    return last_name <=> other.last_name;
}

bool Student::operator==(const Student& other) const
{
    return last_name == other.last_name
        && first_name == other.first_name;
}

std::istream& operator>>(std::istream& in,
                         Student& s)
{
    std::string line;

    while (std::getline(in, line)
           && !line.empty()) {

        std::stringstream ss{line};
        std::string label;
        ss >> label;

        if (label == "Name") {

            ss >> s.first_name;
            std::getline(ss, s.last_name);

            if (!s.last_name.empty()
                && s.last_name[0] == ' ') {
                s.last_name.erase(0, 1);
            }
        }
        else if (label == "Quiz") {

            std::copy(
                std::istream_iterator<int>{ss},
                std::istream_iterator<int>{},
                std::back_inserter(s.quiz)
            );
        }
        else if (label == "HW") {

            std::copy(
                std::istream_iterator<int>{ss},
                std::istream_iterator<int>{},
                std::back_inserter(s.hw)
            );
        }
        else if (label == "Final") {

            ss >> s.final_score;
        }
    }
    return in;
}

std::ostream& operator<<(std::ostream& out,
                         const Student& s)
{
    out << std::left << std::setw(8)
        << "Name:" << s.first_name
        << ' ' << s.last_name << '\n';

    out << std::left << std::setw(8)
        << "HW Ave:" << s.hw_avg << '\n';

    out << std::left << std::setw(8)
        << "QZ Ave:" << s.quiz_avg << '\n';

    out << std::left << std::setw(8)
        << "Final:" << s.final_score << '\n';

    out << std::left << std::setw(8)
        << "Total:" << s.course_score << '\n';

    out << std::left << std::setw(8)
        << "Grade:" << s.course_grade
        << "\n";

    return out;
}

void Gradebook::compute_grades()
{
    std::ranges::for_each(students,
                          [](Student& s) {
                              s.compute_grade();
                          });
}

void Gradebook::sort()
{
    std::ranges::sort(students);
}

void Gradebook::validate() const
{
    std::ranges::for_each(students,
                          [](const Student& s) {
                              s.validate();
                          });
}

std::istream& operator>>(std::istream& in,
                         Gradebook& b)
{
    Student s;
    while (in >> s) {
        b.students.push_back(s);
        s = Student{};
    }
    return in;
}

std::ostream& operator<<(std::ostream& out,
                         const Gradebook& b)
{
    std::ranges::for_each(b.students,
                          [&](const Student& s) {
                              out << s << '\n';
                          });

    return out;
}