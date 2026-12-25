// Author: Nezahat Cetin
// Date: 24.12.2026
// Description: Concrete grading policy that maps numeric averages to YT (Pass) or YZ (Fail).

#ifndef PASSFAILGRADING_H
#define PASSFAILGRADING_H

#include "GradingPolicy.h"

class PassFailGrading : public GradingPolicy {
public:
    std::string letterFor(double average, bool passed) const override;
};

#endif
