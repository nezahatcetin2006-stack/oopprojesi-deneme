// Yazan: Nisanur Kaya
// Tarih: 24.12.2026
// Assessment class'inin method'lari

#include "Assessment.h"
#include <stdexcept>

// Agirlik 0'dan buyuk degilse nesne hic olusmaz
Assessment::Assessment(const std::string& name, double weight)
    : name(name), weight(weight) {
    if (!(weight > 0)) {
        throw std::invalid_argument("Agirlik 0'dan buyuk olmalidir.");
    }
}

std::string Assessment::getName() const {
    return name;
}

double Assessment::getWeight() const {
    return weight;
}

// getMaxScore() virtual oldugu icin Exam, Homework veya Project'inki calisir
void Assessment::validateScore(double score) const {
    if (!(score >= 0 && score <= getMaxScore())) {
        throw std::out_of_range("Gecersiz not: 0 ile en yuksek not arasinda olmalidir.");
    }
}

// Varsayilan: asgari not kosulu yok
bool Assessment::isPassing(double /*score*/) const {
    return true;
}
