// GradeCalculator.cpp
// Stateless implementations of the grade math. Each function handles the
// "no scores" case explicitly so callers never see a divide-by-zero or
// an undefined min/max on an empty range.

#include "GradeCalculator.h"
#include <algorithm>
#include <numeric>

namespace GradeCalculator {

    double average(const Student& student) {
        const auto& scores = student.getScores();
        if (scores.empty()) {
            return 0.0;
        }
        // Sum the numeric component of each (subject, score) pair.
        double total = std::accumulate(
            scores.begin(), scores.end(), 0.0,
            [](double acc, const std::pair<std::string, double>& entry) {
                return acc + entry.second;
            });
        return total / static_cast<double>(scores.size());
    }

    double highest(const Student& student) {
        const auto& scores = student.getScores();
        if (scores.empty()) {
            return 0.0;
        }
        auto it = std::max_element(
            scores.begin(), scores.end(),
            [](const auto& a, const auto& b) { return a.second < b.second; });
        return it->second;
    }

    double lowest(const Student& student) {
        const auto& scores = student.getScores();
        if (scores.empty()) {
            return 0.0;
        }
        auto it = std::min_element(
            scores.begin(), scores.end(),
            [](const auto& a, const auto& b) { return a.second < b.second; });
        return it->second;
    }

    char letterGrade(double avg) {
        // Boundaries are inclusive on the lower end: 90.0 is an A, 89.99 is a B.
        if (avg >= 90.0) return 'A';
        if (avg >= 80.0) return 'B';
        if (avg >= 70.0) return 'C';
        if (avg >= 60.0) return 'D';
        return 'F';
    }

    char letterGrade(const Student& student) {
        return letterGrade(average(student));
    }

    bool isPassing(const Student& student) {
        return average(student) >= 60.0;
    }
}
