/*
- Yazar: Zehra Sodaci
- Tarih: 25.12.2026
- Aciklama: Instructor sinifi.
 */
#ifndef INSTRUCTOR_H
#define INSTRUCTOR_H

#include "User.h"
#include <vector>
using namespace std;

class Assessment;
class GradingPolicy;

class Instructor : public User {
private:
    string title;
    vector<Assessment*> ownedAssessments;
    vector<GradingPolicy*> ownedPolicies;

public:
    Instructor(int userID, const string& name,
               const string& username, const string& password,
               const string& title);
    ~Instructor() override;

    string getTitle() const;
    string getRole() const override;
    void showMenu(Department& dept) override;
    void printProperties() const override;
};

#endif