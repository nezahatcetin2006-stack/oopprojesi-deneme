// Yazan: Nisanur Kaya
// Tarih: 24.12.2026
// Exam: 100 uzerinden notlandirilan sinav

#ifndef EXAM_H
#define EXAM_H

#include "Assessment.h"

class Exam : public Assessment {
private:
    double minScore;   // gecmek icin gereken en dusuk not (yoksa 0)

public:
    Exam(const std::string& name, double weight, double minScore = 0);

    double getMaxScore() const override;
    double contribution(double score) const override;
    bool isPassing(double score) const override;
};

#endif
