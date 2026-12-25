/*
- Yazar: Zehra Sodaci
- Tarih: 24.12.2026
- Aciklama: Department sinifi metotlari.
 */
#include "Department.h"
#include "User.h"
#include "Student.h"
#include "Course.h"
#include <iostream>
#include <stdexcept>
using namespace std;

Department::Department(const string& name) : name(name) {}

string Department::getName() const {
    return name;
}

const vector<Course*>& Department::getCourses() const {
    return courses;
}

void Department::addUser(User* u) {
    if (u != nullptr) {
        users.push_back(u);
    }
}

void Department::addCourse(Course* c) {
    if (c != nullptr) {
        courses.push_back(c);
    }
}

void Department::printCourses() const {
    if (courses.empty()) {
        cout << "Bolumde kayitli ders bulunmamaktadir." << endl;
        return;
    }

    cout << "\n=== " << name << " Dersleri ===" << endl;
    for (const Course* c : courses) {
        if (c != nullptr) {
            c->printProperties();
        }
    }
}

User* Department::login(const string& user, const string& pass) const {
    for (User* u : users) {
        if (u != nullptr && u->checkAccount(user, pass)) {
            return u;
        }
    }
    return nullptr;
}

Course* Department::findCourse(int courseID) const {
    for (Course* c : courses) {
        if (c != nullptr && c->getID() == courseID) {
            return c;
        }
    }
    cout << "Ders bulunamadi: " << courseID << endl;
    return nullptr;
}

int Department::totalCredits(int studentID) const {
    int toplam = 0;
    for (const Course* c : courses) {
        if (c != nullptr && c->hasStudent(studentID)) {
            toplam += c->getCredits();
        }
    }
    return toplam;
}

bool Department::enroll(Student* s, int courseID) {
    if (s == nullptr) {
        return false;
    }

    Course* c = findCourse(courseID);
    if (c == nullptr) {
        return false;
    }

    if (totalCredits(s->getID()) + c->getCredits() > s->getMaxCredits()) {
        cout << "Kredi siniri asildi." << endl;
        return false;
    }

    try {
        c->enroll(s);
        return true;
    } catch (const exception& e) {
        cout << "Kayit basarisiz: " << e.what() << endl;
        return false;
    }
}
