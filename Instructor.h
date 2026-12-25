/*
 * Yazar: Zehra Sodaci
 * Tarih: 24.12.2026
 * Aciklama: Instructor sinifi.
 */
#ifndef INSTRUCTOR_H
#define INSTRUCTOR_H

#include "User.h"
using namespace std;

class Instructor : public User {
private:
    string title;

public:
    Instructor(int userID, const string& name,
               const string& username, const string& password,
               const string& title);

    string getTitle() const;
    string getRole() const override;
    void showMenu(Department& dept) override;
    void printProperties() const override;
};

#endif
