/*
- Yazar: Zehra Sodaci
- Tarih: 24.12.2026
- Aciklama: Program giris noktasi, ornek veriler ve modul testleri.
 */
#include "Menu.h"
#include "Department.h"
#include "Student.h"
#include "Instructor.h"
#include "Course.h"
#include "Exam.h"
#include "Homework.h"
#include "Project.h"
#include "LetterGrading.h"
#include "PassFailGrading.h"
#include <iostream>
#include <vector>
using namespace std;

int main() {
    Department dept("Bilgisayar Muhendisligi");

    // En az 2 ogretim elemani
    Instructor* h1 = new Instructor(201, "Ahmet Yilmaz", "ayilmaz", "1234", "Dr.");
    Instructor* h2 = new Instructor(202, "Elif Kaya", "ekaya", "1234", "Doc. Dr.");

    // En az 5 ogrenci (grup uyeleri + 1 ornek ogrenci)
    Student* s1 = new Student(1001, "Nisanur Kaya", "nkaya", "12345", 30);
    Student* s2 = new Student(1002, "Nezahat Cetin", "ncetin", "12345", 30);
    Student* s3 = new Student(1003, "Esila Ezgisu Bektas", "ebektas", "12345", 30);
    Student* s4 = new Student(1004, "Zehra Sodaci", "zsodaci", "12345", 30);
    Student* s5 = new Student(1005, "Ali Kaya", "akaya", "12345", 30);

    dept.addUser(h1);
    dept.addUser(h2);
    dept.addUser(s1);
    dept.addUser(s2);
    dept.addUser(s3);
    dept.addUser(s4);
    dept.addUser(s5);

    // Notlandirma politikalari
    GradingPolicy* letterPolicy1 = new LetterGrading();
    GradingPolicy* letterPolicy2 = new LetterGrading();
    GradingPolicy* letterPolicy3 = new LetterGrading();
    GradingPolicy* passFailPolicy = new PassFailGrading();

    // En az 4 ders
    Course* c1 = new Course(101, "Nesne Tabanli Programlama I", 4, 40, h1);
    Course* c2 = new Course(102, "Veri Yapilari", 4, 35, h1);
    Course* c3 = new Course(103, "Sayisal Tasarim", 3, 30, h2);
    Course* c4 = new Course(104, "Muhendislik Etigi ve Seminer", 2, 50, h2);

    c1->setPolicy(letterPolicy1);
    c2->setPolicy(letterPolicy2);
    c3->setPolicy(letterPolicy3);
    c4->setPolicy(passFailPolicy);

    // Her derse en az 3 degerlendirme (toplam agirlik = 100, tum turler kullanildi)
    vector<Assessment*> assessments;

    Assessment* c1Vize = new Exam("Vize", 30.0, 0.0);
    Assessment* c1Odev = new Homework("Odev", 20.0, 10.0);
    Assessment* c1Final = new Exam("Final", 50.0, 40.0);
    c1->addAssessment(c1Vize);
    c1->addAssessment(c1Odev);
    c1->addAssessment(c1Final);
    assessments.push_back(c1Vize);
    assessments.push_back(c1Odev);
    assessments.push_back(c1Final);

    Assessment* c2Vize = new Exam("Vize", 35.0, 0.0);
    Assessment* c2Proje = new Project("Proje", 25.0, 10.0);
    Assessment* c2Final = new Exam("Final", 40.0, 40.0);
    c2->addAssessment(c2Vize);
    c2->addAssessment(c2Proje);
    c2->addAssessment(c2Final);
    assessments.push_back(c2Vize);
    assessments.push_back(c2Proje);
    assessments.push_back(c2Final);

    Assessment* c3Lab = new Homework("Lab", 25.0, 10.0);
    Assessment* c3Vize = new Exam("Vize", 30.0, 0.0);
    Assessment* c3Final = new Exam("Final", 45.0, 40.0);
    c3->addAssessment(c3Lab);
    c3->addAssessment(c3Vize);
    c3->addAssessment(c3Final);
    assessments.push_back(c3Lab);
    assessments.push_back(c3Vize);
    assessments.push_back(c3Final);

    Assessment* c4Sunum = new Homework("Sunum", 20.0, 10.0);
    Assessment* c4Rapor = new Project("Rapor", 30.0, 5.0);
    Assessment* c4Sinav = new Exam("Final", 50.0, 40.0);
    c4->addAssessment(c4Sunum);
    c4->addAssessment(c4Rapor);
    c4->addAssessment(c4Sinav);
    assessments.push_back(c4Sunum);
    assessments.push_back(c4Rapor);
    assessments.push_back(c4Sinav);

    dept.addCourse(c1);
    dept.addCourse(c2);
    dept.addCourse(c3);
    dept.addCourse(c4);

    // Ornek baslangic kayitlari
    dept.enroll(s1, 101);
    dept.enroll(s5, 101);
    dept.enroll(s4, 102);

    Menu anaMenu("Ana Menu");
    anaMenu.run(dept);

    // Bellek temizligi
    for (Assessment* a : assessments) {
        delete a;
    }

    delete letterPolicy1;
    delete letterPolicy2;
    delete letterPolicy3;
    delete passFailPolicy;

    delete c1;
    delete c2;
    delete c3;
    delete c4;

    delete h1;
    delete h2;
    delete s1;
    delete s2;
    delete s3;
    delete s4;
    delete s5;

    return 0;
}
