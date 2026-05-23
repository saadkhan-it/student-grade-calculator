// GradeCalculator.h
// Pure functions that compute statistics and letter grades from a Student's
// score list. Stateless on purpose — easier to unit-test and reason about.

#ifndef GRADE_CALCULATOR_H
#define GRADE_CALCULATOR_H

#include "Student.h"
#include <string>

namespace GradeCalculator {

    // Arithmetic mean of all scores. Returns 0.0 if the student has no scores
    // so the caller doesn't need to special-case the empty input.
    double average(const Student& student);

    // Highest individual subject score, or 0.0 if no scores recorded.
    double highest(const Student& student);

    // Lowest individual subject score, or 0.0 if no scores recorded.
    double lowest(const Student& student);

    // Map a numeric average to a letter grade using the standard US scale:
    //   A: >= 90, B: >= 80, C: >= 70, D: >= 60, F: otherwise.
    char letterGrade(double average);

    // Convenience wrapper: letterGrade(average(student)).
    char letterGrade(const Student& student);

    // True if the student's average is at the passing threshold (60.0).
    bool isPassing(const Student& student);
}

#endif // GRADE_CALCULATOR_H
