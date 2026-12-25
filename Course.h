// Yazan: Esila Ezgisu Bektas
// Tarih: 25.12.2026
// Course ve CourseStatus tanimlari

#ifndef COURSE_H
#define COURSE_H

#include <string>
#include <vector>
#include "Enrollment.h"

class Instructor;
class Student;
class Assessment;
class GradingPolicy;

// dersin durumlari
enum class CourseStatus {
    Open,
    Grading,
    Finalized
};

class Course {
    private:
        int courseID;
        std::string name;
        int credits;
        int capacity;
        CourseStatus status;
        // Sahiplik (Ownership): instructor, assessments ve policy pointer'lari
        // disaridan (Department / main / Instructor) yonetilir; Course bunlari delete etmez.
        Instructor* instructor;
        std::vector<Assessment*> assessments;
        std::vector<Enrollment> enrollments;
        GradingPolicy* policy;

    public:
        Course(int courseID, std::string name, int credits, int capacity, Instructor* instructor);
        ~Course();

        // getterlar
        int getID() const;
        int getCredits() const;
        std::string getName() const;
        CourseStatus getStatus() const;
        Instructor* getInstructor() const;
        bool isTaughtBy(const Instructor* inst) const;

        // kayit ve degerlendirme islemleri
        void addAssessment(Assessment* a);
        void setPolicy(GradingPolicy* p);
        void enroll(Student* s);
        void drop(int studentID);

        // not islemleri ve ekrana yazdirma
        void startGrading();
        void enterScore(int studentID, int index, double score);
        void finalizeGrades();
        void printGradeList() const;
        void printProperties() const;
        bool hasStudent(int studentID) const;
        bool printStudentGrades(int studentID) const;
        std::size_t getAssessmentCount() const;
        std::string getAssessmentName(std::size_t index) const;
};

#endif // COURSE_H