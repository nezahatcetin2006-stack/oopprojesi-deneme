// Yazan: Nisanur Kaya
// Tarih: 24.12.2026
// Homework class'inin method'lari

#include "Homework.h"
#include <stdexcept>

// maxScore ile bolme yapildigi icin 0 olamaz
Homework::Homework(const std::string& name, double weight, double maxScore)
    : Assessment(name, weight), maxScore(maxScore) {
    if (!(maxScore > 0)) {
        throw std::invalid_argument("Odevin en yuksek notu 0'dan buyuk olmalidir.");
    }
}

double Homework::getMaxScore() const {
    return maxScore;
}

double Homework::contribution(double score) const {
    return getWeight() * score / maxScore;
}
