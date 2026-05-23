// Student.h
// Declares the Student class, which stores a student's identity and their
// list of subject scores. All grade/statistics logic lives in GradeCalculator;
// Student is intentionally kept as a plain data container.

#ifndef STUDENT_H
#define STUDENT_H

#include <string>
#include <vector>

class Student {
public:
    // Construct a student with a name and a unique numeric ID.
    Student(const std::string& name, int id);

    // Add a score for a named subject. Scores are expected to be 0-100,
    // but no clamping is done here so callers can detect bad input upstream.
    void addScore(const std::string& subject, double score);

    // Accessors used by GradeCalculator and the reporting code in main.
    const std::string& getName() const;
    int getId() const;
    const std::vector<std::pair<std::string, double>>& getScores() const;

private:
    std::string name_;
    int id_;
    // Pair of (subject, score). A vector is used (rather than a map) so the
    // original entry order is preserved when printing reports.
    std::vector<std::pair<std::string, double>> scores_;
};

#endif // STUDENT_H
