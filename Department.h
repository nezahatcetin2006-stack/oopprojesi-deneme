/*
- Yazar: Zehra Sodaci
- Tarih: 24.12.2026
- Aciklama: Department sinifi ve tanimlari.
 */
#ifndef DEPARTMENT_H
#define DEPARTMENT_H

#include <string>
#include <vector>

class User;
class Student;
class Course;

class Department {
private:
    std::string name;
    std::vector<User*> users;
    std::vector<Course*> courses;

public:
    explicit Department(const std::string& name);
    ~Department() = default;

    std::string getName() const;
    const std::vector<Course*>& getCourses() const;

    void addUser(User* u);
    void addCourse(Course* c);
    void printCourses() const;

    User* login(const std::string& user, const std::string& pass) const;
    Course* findCourse(int courseID) const;
    int totalCredits(int studentID) const;
    bool enroll(Student* s, int courseID);
};

#endif // DEPARTMENT_H
