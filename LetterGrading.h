// Author: Nezahat Cetin
// Date: 24.12.2026
// Description: Concrete grading policy that maps numeric averages to letter grades (AA-FF).

#ifndef LETTERGRADING_H
#define LETTERGRADING_H

#include "GradingPolicy.h"

class LetterGrading : public GradingPolicy {
public:
    std::string letterFor(double average, bool passed) const override;
};

#endif
