// Student.cpp
// Implementation of the Student class. Kept deliberately small — the class
// is just a typed container; arithmetic on scores belongs in GradeCalculator.

#include "Student.h"

Student::Student(const std::string& name, int id)
    : name_(name), id_(id) {
    // scores_ starts empty; callers populate it via addScore().
}

void Student::addScore(const std::string& subject, double score) {
    scores_.emplace_back(subject, score);
}

const std::string& Student::getName() const {
    return name_;
}

int Student::getId() const {
    return id_;
}

const std::vector<std::pair<std::string, double>>& Student::getScores() const {
    return scores_;
}
