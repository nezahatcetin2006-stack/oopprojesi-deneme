// Yazan: Nisanur Kaya
// Tarih: 24.12.2026
// Project: 100 uzerinden notlandirilan, ek puani olabilen proje

#ifndef PROJECT_H
#define PROJECT_H

#include "Assessment.h"

class Project : public Assessment {
private:
    double bonusLimit;   // verilebilecek ek puan (ornegin 10)

public:
    Project(const std::string& name, double weight, double bonusLimit = 0);

    double getMaxScore() const override;
    double contribution(double score) const override;
};

#endif
