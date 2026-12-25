/*
- Yazar: Zehra Sodaci
- Tarih: 24.12.2026
- Aciklama: User temel sinifi.
 */
#ifndef USER_H
#define USER_H

#include <string>
using namespace std;

class Department;

class User {
protected:
    int userID;
    string name;
    string username;
    string passwordHash;

public:
    User(int userID, const string& name,
         const string& username, const string& password);

    virtual ~User() = default;

    int getID() const;
    string getName() const { return name; }
    bool checkAccount(const string& user, const string& pass) const;

    virtual string getRole() const = 0;
    virtual void showMenu(Department& dept) = 0;
    virtual void printProperties() const = 0;
};

#endif
