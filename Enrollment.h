// Author: Nezahat Cetin
// Date: 24.12.2026
// Description: Represents a student's enrollment in a course, storing scores, average, and letter grade.

#ifndef ENROLLMENT_H
#define ENROLLMENT_H

#include <string>
#include <vector>

class Student;
class Assessment;

class Enrollment {
private:
    Student* student;
    std::vector<double> scores;
    double average;
    std::string letterGrade;

public:
    explicit Enrollment(Student* student);

    Student* getStudent() const;
    const std::vector<double>& getScores() const;
    double getAverage() const;
    std::string getLetterGrade() const;

    void setScore(int index, double score);
    double calculateAverage(const std::vector<Assessment*>& assessments);
    void setLetterGrade(const std::string& g);
};

#endif
