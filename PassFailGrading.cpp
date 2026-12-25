// Author: Nezahat Cetin
// Date: 24.12.2026
// Description: Implementation of PassFailGrading policy.

#include "PassFailGrading.h"
#include <cmath>

std::string PassFailGrading::letterFor(double average, bool passed) const {
    double rounded = std::round(average * 100.0) / 100.0;

    if (passed && rounded >= 60.0) {
        return "YT";
    }
    return "YZ";
}
