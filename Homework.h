// Yazan: Nisanur Kaya
// Tarih: 24.12.2026
// Homework: maxScore uzerinden notlandirilan odev

#ifndef HOMEWORK_H
#define HOMEWORK_H

#include "Assessment.h"

class Homework : public Assessment {
private:
    double maxScore;   // odevin en yuksek notu (ornegin 10)

public:
    Homework(const std::string& name, double weight, double maxScore);

    double getMaxScore() const override;
    double contribution(double score) const override;
};

#endif
