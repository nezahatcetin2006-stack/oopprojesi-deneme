// Author: Nezahat Cetin
// Date: 24.12.2026
// Description: Implementation of Enrollment class methods.

#include "Enrollment.h"
#include "Assessment.h"
#include <cmath>
#include <stdexcept>

Enrollment::Enrollment(Student* student)
    : student(student), average(0.0), letterGrade("") {}

Student* Enrollment::getStudent() const {
    return student;
}

const std::vector<double>& Enrollment::getScores() const {
    return scores;
}

double Enrollment::getAverage() const {
    return average;
}

std::string Enrollment::getLetterGrade() const {
    return letterGrade;
}

void Enrollment::setScore(int index, double score) {
    if (index < 0) {
        throw std::out_of_range("Assessment index cannot be negative.");
    }
    if (static_cast<size_t>(index) >= scores.size()) {
        scores.resize(static_cast<size_t>(index) + 1, 0.0);
    }
    scores[static_cast<size_t>(index)] = score;
}

double Enrollment::calculateAverage(const std::vector<Assessment*>& assessments) {
    double total = 0.0;

    for (size_t i = 0; i < assessments.size(); ++i) {
        double score = (i < scores.size()) ? scores[i] : 0.0;
        if (assessments[i] != nullptr) {
            total += assessments[i]->contribution(score);
        }
    }

    if (total > 100.0) {
        total = 100.0;
    }

    average = std::round(total * 100.0) / 100.0;
    return average;
}

void Enrollment::setLetterGrade(const std::string& g) {
    letterGrade = g;
}
