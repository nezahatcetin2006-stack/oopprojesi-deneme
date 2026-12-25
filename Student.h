/*
 * Yazar: Zehra Sodaci
 * Tarih: 24.12.2026
 * Aciklama: Student sinifi.
 */
#ifndef STUDENT_H
#define STUDENT_H

#include "User.h"
using namespace std;

class Student : public User {
private:
    int maxCredits;

public:
    Student(int userID, const string& name,
            const string& username, const string& password,
            int maxCredits = 30);

    int getMaxCredits() const;
    string getRole() const override;
    void showMenu(Department& dept) override;
    void printProperties() const override;
};

#endif
