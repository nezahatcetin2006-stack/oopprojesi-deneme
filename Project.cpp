// Yazan: Nisanur Kaya
// Tarih: 24.12.2026
// Project class'inin method'lari

#include "Project.h"
#include <stdexcept>

Project::Project(const std::string& name, double weight, double bonusLimit)
    : Assessment(name, weight), bonusLimit(bonusLimit) {
    if (!(bonusLimit >= 0)) {
        throw std::invalid_argument("Ek puan negatif olamaz.");
    }
}

// Gecerli notlar 0 ile 100 + bonusLimit arasindadir
double Project::getMaxScore() const {
    return 100 + bonusLimit;
}

double Project::contribution(double score) const {
    return getWeight() * score / 100;
}
