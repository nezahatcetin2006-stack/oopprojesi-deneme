// Author: Nezahat Cetin
// Date: 24.12.2026
// Description: Abstract base class defining the grading policy interface (Strategy Pattern).

#ifndef GRADINGPOLICY_H
#define GRADINGPOLICY_H

#include <string>

class GradingPolicy {
public:
    virtual ~GradingPolicy() = default;

    // Pure virtual method to convert numeric average and pass status into a letter grade
    virtual std::string letterFor(double average, bool passed) const = 0;
};

#endif
