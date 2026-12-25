/*
- Yazar: Zehra Sodaci
- Tarih: 25.12.2026
- Aciklama: Instructor sinifi metotlari.
 */
#include "Instructor.h"
#include "Department.h"
#include "Course.h"
#include "Exam.h"
#include "Homework.h"
#include "Project.h"
#include "LetterGrading.h"
#include "PassFailGrading.h"
#include <cstdlib>
#include <iostream>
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
        cin.ignore(10000, '\n');
        cin.get();
        ekraniTemizle();
    }

    bool intOku(const string& etiket, int& deger) {
        cout << etiket;
        cin >> deger;
        if (cin.fail()) {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "Gecersiz giris.\n";
            return false;
        }
        return true;
    }

    bool doubleOku(const string& etiket, double& deger) {
        cout << etiket;
        cin >> deger;
        if (cin.fail()) {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "Gecersiz giris.\n";
            return false;
        }
        return true;
    }
}

Instructor::Instructor(int userID, const string& name,
                       const string& username, const string& password,
                       const string& title)
    : User(userID, name, username, password), title(title) {}

Instructor::~Instructor() {
    for (Assessment* a : ownedAssessments) {
        delete a;
    }
    ownedAssessments.clear();

    for (GradingPolicy* p : ownedPolicies) {
        delete p;
    }
    ownedPolicies.clear();
}

string Instructor::getTitle() const {
    return title;
}

string Instructor::getRole() const {
    return "Instructor";
}

void Instructor::printProperties() const {
    cout << "ID: " << userID
         << " | Unvan: " << title
         << " | Ad: " << name
         << " | Rol: " << getRole() << endl;
}

void Instructor::showMenu(Department& dept) {
    int secim = 0;

    do {
        cout << "\n--- Ogretim Elemani Menusu ---\n";
        cout << "1. Derslerimi listele\n";
        cout << "2. Degerlendirme ekle\n";
        cout << "3. Notlandirma politikasini degistir\n";
        cout << "4. Not girisini baslat\n";
        cout << "5. Not gir\n";
        cout << "6. Notlari kesinlestir\n";
        cout << "7. Not listesini goster\n";
        cout << "8. Oturumu kapat\n";
        if (!intOku("Seciminiz: ", secim)) {
            continue;
        }

        if (secim == 1) {
            ekraniTemizle();
            const vector<Course*>& dersler = dept.getCourses();
            bool bulundu = false;
            for (Course* c : dersler) {
                if (c != nullptr && c->isTaughtBy(this)) {
                    c->printProperties();
                    cout << "-----------------\n";
                    bulundu = true;
                }
            }
            if (!bulundu) {
                cout << "Size ait kayitli ders bulunamadi.\n";
            }
            ekranTemizleVeBekle();
        } else if (secim == 2) {
            int courseID = 0;
            if (!intOku("Ders ID: ", courseID)) {
                continue;
            }
            Course* c = dept.findCourse(courseID);
            if (c == nullptr) {
                cout << "Ders bulunamadi.\n";
                continue;
            }
            if (!c->isTaughtBy(this)) {
                cout << "Bu derse degerlendirme ekleme yetkiniz yok.\n";
                continue;
            }

            cout << "Degerlendirme turu (1: Exam, 2: Homework, 3: Project): ";
            int tur = 0;
            if (!intOku("", tur)) {
                continue;
            }

            string ad;
            cout << "Degerlendirme adi: ";
            cin.ignore(10000, '\n');
            getline(cin, ad);

            double agirlik = 0.0;
            if (!doubleOku("Agirlik: ", agirlik)) {
                continue;
            }

            Assessment* yeni = nullptr;
            try {
                if (tur == 1) {
                    double minScore = 0.0;
                    if (!doubleOku("Minimum gecme notu: ", minScore)) {
                        continue;
                    }
                    yeni = new Exam(ad, agirlik, minScore);
                } else if (tur == 2) {
                    double maxScore = 0.0;
                    if (!doubleOku("Maksimum not: ", maxScore)) {
                        continue;
                    }
                    yeni = new Homework(ad, agirlik, maxScore);
                } else if (tur == 3) {
                    double bonusLimit = 0.0;
                    if (!doubleOku("Bonus limiti: ", bonusLimit)) {
                        continue;
                    }
                    yeni = new Project(ad, agirlik, bonusLimit);
                } else {
                    cout << "Gecersiz degerlendirme turu.\n";
                    continue;
                }

                c->addAssessment(yeni);
                ownedAssessments.push_back(yeni);
                cout << "Degerlendirme eklendi.\n";
                ekranTemizleVeBekle();
            } catch (const exception& e) {
                delete yeni;
                cout << "Islem basarisiz: " << e.what() << endl;
            }
        } else if (secim == 3) {
            int courseID = 0;
            if (!intOku("Ders ID: ", courseID)) {
                continue;
            }
            Course* c = dept.findCourse(courseID);
            if (c == nullptr) {
                cout << "Ders bulunamadi.\n";
                continue;
            }
            if (!c->isTaughtBy(this)) {
                cout << "Bu dersin politikasini degistirme yetkiniz yok.\n";
                continue;
            }

            cout << "Politika (1: LetterGrading, 2: PassFailGrading): ";
            int pol = 0;
            if (!intOku("", pol)) {
                continue;
            }

            GradingPolicy* yeniPol = nullptr;
            try {
                if (pol == 1) {
                    yeniPol = new LetterGrading();
                } else if (pol == 2) {
                    yeniPol = new PassFailGrading();
                } else {
                    cout << "Gecersiz politika secimi.\n";
                    continue;
                }

                c->setPolicy(yeniPol);
                ownedPolicies.push_back(yeniPol);
                cout << "Notlandirma politikasi guncellendi.\n";
                ekranTemizleVeBekle();
            } catch (const exception& e) {
                delete yeniPol;
                cout << "Islem basarisiz: " << e.what() << endl;
            }
        } else if (secim == 4) {
            int courseID = 0;
            if (!intOku("Ders ID: ", courseID)) {
                continue;
            }
            Course* c = dept.findCourse(courseID);
            if (c == nullptr) {
                cout << "Ders bulunamadi.\n";
                continue;
            }
            if (!c->isTaughtBy(this)) {
                cout << "Bu dersin not girisini baslatma yetkiniz yok.\n";
                continue;
            }
            try {
                c->startGrading();
                cout << "Not girisi baslatildi.\n";
                ekranTemizleVeBekle();
            } catch (const exception& e) {
                cout << "Islem basarisiz: " << e.what() << endl;
            }
        } else if (secim == 5) {
            int courseID = 0, studentID = 0, sira = 0;
            double score = 0.0;
            if (!intOku("Ders ID: ", courseID)) {
                continue;
            }
            Course* c = dept.findCourse(courseID);
            if (c == nullptr) {
                cout << "Ders bulunamadi.\n";
                continue;
            }
            if (!c->isTaughtBy(this)) {
                cout << "Bu derse not girme yetkiniz yok.\n";
                continue;
            }
            size_t adet = c->getAssessmentCount();
            if (adet == 0) {
                cout << "Bu ders icin tanimli notlandirma bulunmamaktadir.\n";
                ekranTemizleVeBekle();
                continue;
            }

            cout << "\nDersin notlandirma kalemleri:\n";
            for (size_t i = 0; i < adet; ++i) {
                cout << "  " << (i + 1) << " - " << c->getAssessmentName(i) << "\n";
            }

            if (!intOku("\nOgrenci ID: ", studentID)) {
                continue;
            }
            cout << "Notlandirma secimi (1-" << adet << "): ";
            if (!intOku("", sira)) {
                continue;
            }
            if (!doubleOku("Not: ", score)) {
                continue;
            }

            if (sira < 1 || static_cast<size_t>(sira) > adet) {
                cout << "Gecersiz deger veya sira secimi.\n";
                continue;
            }

            try {
                c->enterScore(studentID, sira - 1, score);
                cout << "Notlar basariyla girildi.\n";
                ekranTemizleVeBekle();
            } catch (const exception& e) {
                cout << "Islem basarisiz: " << e.what() << endl;
            }
        } else if (secim == 6) {
            int courseID = 0;
            if (!intOku("Ders ID: ", courseID)) {
                continue;
            }
            Course* c = dept.findCourse(courseID);
            if (c == nullptr) {
                cout << "Ders bulunamadi.\n";
                continue;
            }
            if (!c->isTaughtBy(this)) {
                cout << "Bu dersin notlarini kesinlestirme yetkiniz yok.\n";
                continue;
            }
            try {
                c->finalizeGrades();
                cout << "Notlar kesinlestirildi.\n";
                ekranTemizleVeBekle();
            } catch (const exception& e) {
                cout << "Islem basarisiz: " << e.what() << endl;
            }
        } else if (secim == 7) {
            int courseID = 0;
            if (!intOku("Ders ID: ", courseID)) {
                continue;
            }
            Course* c = dept.findCourse(courseID);
            if (c == nullptr) {
                cout << "Ders bulunamadi.\n";
                continue;
            }
            if (!c->isTaughtBy(this)) {
                cout << "Bu dersin not listesini goruntuleme yetkiniz yok.\n";
                continue;
            }
            c->printGradeList();
            ekranTemizleVeBekle();
        } else if (secim == 8) {
            cout << "Oturum kapatiliyor.\n";
        } else {
            cout << "Gecersiz secim.\n";
        }
    } while (secim != 8);
}
