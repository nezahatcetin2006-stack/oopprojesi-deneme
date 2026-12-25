/*
- Yazar: Zehra Sodaci
- Tarih: 25.12.2026
- Aciklama: Student sinifi metotlari.
 */
#include "Student.h"
#include "Department.h"
#include "Course.h"
#include <cstdlib>
#include <iostream>
#include <limits>
#include <stdexcept>
using namespace std;

namespace {
    void ekraniTemizle() {
#ifdef _WIN32
        system("cls");
#else
        system("clear");
#endif
    }

    void ekranTemizleVeBekle() {
        cout << "\nDevam etmek icin Enter'a basin...";
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cin.get();
        ekraniTemizle();
    }
}

Student::Student(int userID, const string& name,
                 const string& username, const string& password,
                 int maxCredits)
    : User(userID, name, username, password), maxCredits(maxCredits) {}

int Student::getMaxCredits() const {
    return maxCredits;
}

string Student::getRole() const {
    return "Student";
}

void Student::printProperties() const {
    cout << "ID: " << userID
         << " | Ad: " << name
         << " | Rol: " << getRole()
         << " | Max Kredi: " << maxCredits << endl;
}

void Student::showMenu(Department& dept) {
    int secim = 0;

    do {
        cout << "\n--- Ogrenci Menusu ---\n";
        cout << "1. Dersleri listele\n";
        cout << "2. Derse kaydol\n";
        cout << "3. Dersi birak\n";
        cout << "4. Derslerimi ve notlarimi goster\n";
        cout << "5. Oturumu kapat\n";
        cout << "Seciminiz: ";
        cin >> secim;

        if (cin.fail()) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Gecersiz giris.\n";
            continue;
        }
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        if (secim == 1) {
            ekraniTemizle();
            const vector<Course*>& dersler = dept.getCourses();
            bool acikDersVar = false;
            cout << "\n--- Acik Dersler ---\n";
            for (Course* c : dersler) {
                if (c != nullptr && c->getStatus() == CourseStatus::Open) {
                    c->printProperties();
                    cout << "-----------------\n";
                    acikDersVar = true;
                }
            }
            if (!acikDersVar) {
                cout << "Kayda acik ders bulunamadi.\n";
            }
            ekranTemizleVeBekle();
        } else if (secim == 2) {
            int courseID = 0;
            cout << "Ders ID: ";
            cin >> courseID;

            if (cin.fail()) {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "Gecersiz Ders ID.\n";
                continue;
            }
            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            try {
                if (dept.enroll(this, courseID)) {
                    cout << "Derse kayit basarili.\n";
                }
            } catch (const exception& e) {
                cout << "Islem basarisiz: " << e.what() << endl;
            }
            ekranTemizleVeBekle();
        } else if (secim == 3) {
            int courseID = 0;
            cout << "Ders ID: ";
            cin >> courseID;

            if (cin.fail()) {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "Gecersiz Ders ID.\n";
                continue;
            }
            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            Course* c = dept.findCourse(courseID);
            if (c != nullptr) {
                try {
                    c->drop(userID);
                    cout << "Ders birakildi.\n";
                } catch (const exception& e) {
                    cout << "Islem basarisiz: " << e.what() << endl;
                }
            } else {
                cout << "Ders bulunamadi.\n";
            }
            ekranTemizleVeBekle();
        } else if (secim == 4) {
            ekraniTemizle();
            cout << "\n--- Ogrenci Bilgileri ---\n";
            printProperties();
            cout << "Toplam Kredi: " << dept.totalCredits(userID)
                 << " / " << maxCredits << "\n";

            cout << "\n--- Derslerim ve Notlarim ---\n";
            bool kayitVar = false;
            for (Course* c : dept.getCourses()) {
                if (c != nullptr && c->printStudentGrades(userID)) {
                    kayitVar = true;
                }
            }
            if (!kayitVar) {
                cout << "Kayitli ders bulunamadi.\n";
            }
            ekranTemizleVeBekle();
        } else if (secim == 5) {
            cout << "Oturum kapatiliyor.\n";
        } else {
            cout << "Gecersiz secim.\n";
        }
    } while (secim != 5);
}
