// main.cpp
// Entry point and interactive driver. Lets the user add students, enter
// scores, and print a grade report. The I/O lives here on purpose so that
// Student and GradeCalculator stay pure and easy to test.

#include "Student.h"
#include "GradeCalculator.h"

#include <iomanip>
#include <iostream>
#include <limits>
#include <string>
#include <vector>

// Print a header bar with a centered title. Purely cosmetic.
static void printBanner(const std::string& title) {
    std::cout << "\n==================================================\n";
    std::cout << "  " << title << "\n";
    std::cout << "==================================================\n";
}

// Print a full grade report for one student: every subject score, then
// average / highest / lowest / letter grade / pass-fail.
static void printReport(const Student& student) {
    printBanner("Grade Report: " + student.getName() +
                " (ID " + std::to_string(student.getId()) + ")");

    const auto& scores = student.getScores();
    if (scores.empty()) {
        std::cout << "  (no scores recorded)\n";
        return;
    }

    std::cout << std::fixed << std::setprecision(2);
    for (const auto& entry : scores) {
        std::cout << "  " << std::left << std::setw(20) << entry.first
                  << std::right << std::setw(6) << entry.second << "\n";
    }

    std::cout << "--------------------------------------------------\n";
    std::cout << "  Average : " << GradeCalculator::average(student) << "\n";
    std::cout << "  Highest : " << GradeCalculator::highest(student) << "\n";
    std::cout << "  Lowest  : " << GradeCalculator::lowest(student) << "\n";
    std::cout << "  Grade   : " << GradeCalculator::letterGrade(student) << "\n";
    std::cout << "  Status  : "
              << (GradeCalculator::isPassing(student) ? "PASS" : "FAIL")
              << "\n";
}

// Recover from a failed numeric extraction so the next prompt isn't skipped.
static void resetCin() {
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

int main() {
    std::vector<Student> students;
    int nextId = 1001;

    printBanner("Student Grade Calculator");
    std::cout << "Enter '1' to add a student, '2' to print all reports, "
                 "'0' to quit.\n";

    while (true) {
        std::cout << "\n> ";
        int choice = -1;
        if (!(std::cin >> choice)) {
            resetCin();
            std::cout << "Please enter 0, 1, or 2.\n";
            continue;
        }

        if (choice == 0) {
            std::cout << "Goodbye.\n";
            break;
        }

        if (choice == 1) {
            std::cout << "Student name: ";
            std::string name;
            std::cin >> std::ws;
            std::getline(std::cin, name);

            Student s(name, nextId++);

            std::cout << "How many subjects? ";
            int n = 0;
            if (!(std::cin >> n) || n < 0) {
                resetCin();
                std::cout << "Invalid count, skipping student.\n";
                continue;
            }

            for (int i = 0; i < n; ++i) {
                std::cout << "  Subject " << (i + 1) << " name: ";
                std::string subject;
                std::cin >> std::ws;
                std::getline(std::cin, subject);

                std::cout << "  Subject " << (i + 1) << " score (0-100): ";
                double score = 0.0;
                if (!(std::cin >> score)) {
                    resetCin();
                    std::cout << "  Bad score, recording as 0.\n";
                    score = 0.0;
                }
                s.addScore(subject, score);
            }

            students.push_back(s);
            std::cout << "Added " << s.getName() << " (ID " << s.getId() << ").\n";
            continue;
        }

        if (choice == 2) {
            if (students.empty()) {
                std::cout << "No students yet — add one first.\n";
                continue;
            }
            for (const auto& s : students) {
                printReport(s);
            }
            continue;
        }

        std::cout << "Unknown option. Use 0, 1, or 2.\n";
    }

    return 0;
}
