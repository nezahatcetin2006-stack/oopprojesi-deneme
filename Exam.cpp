// Yazan: Nisanur Kaya
// Tarih: 24.12.2026
// Exam class'inin method'lari

#include "Exam.h"
#include <stdexcept>

// Ad ve agirligi base class'in constructor'i kaydeder
Exam::Exam(const std::string& name, double weight, double minScore)
    : Assessment(name, weight), minScore(minScore) {
    if (!(minScore >= 0 && minScore <= 100)) {
        throw std::invalid_argument("Asgari not 0 ile 100 arasinda olmalidir.");
    }
}

double Exam::getMaxScore() const {
    return 100;
}

// weight base class'ta private oldugu icin getWeight() ile alinir
double Exam::contribution(double score) const {
    return getWeight() * score / 100;
}

bool Exam::isPassing(double score) const {
    return score >= minScore;
}
