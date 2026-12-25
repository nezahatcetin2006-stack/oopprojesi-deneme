// Yazan: Esila Ezgisu Bektas
// Tarih: 25.12.2026
// Course sinifinin fonksiyonlari

#include "Course.h"
#include "Instructor.h"
#include "Student.h"
#include "Assessment.h"
#include "GradingPolicy.h"

#include <cmath>
#include <iostream>
#include <iomanip>
#include <stdexcept>

// constructor
Course::Course(int courseID, std::string name, int credits, int capacity, Instructor* instructor)
    : courseID(courseID), name(name), credits(credits), capacity(capacity),
      status(CourseStatus::Open), instructor(instructor), policy(nullptr) {
}

Course::~Course() {
    assessments.clear();
    enrollments.clear();
    policy = nullptr;
    instructor = nullptr;
}

int Course::getID() const {
    return courseID;
}

int Course::getCredits() const {
    return credits;
}

std::string Course::getName() const {
    return name;
}

CourseStatus Course::getStatus() const {
    return status;
}

Instructor* Course::getInstructor() const {
    return instructor;
}

bool Course::isTaughtBy(const Instructor* inst) const {
    return instructor != nullptr && inst != nullptr && instructor->getID() == inst->getID();
}

// derse degerlendirme ekleme (agirlik toplami 100u gecmemeli)
void Course::addAssessment(Assessment* a) {
    if (status != CourseStatus::Open) {
        throw std::runtime_error("Ders acik degilken degerlendirme eklenemez.");
    }
    if (a == nullptr) {
        throw std::invalid_argument("Gecersiz degerlendirme.");
    }

    double toplam = 0.0;
    for (std::size_t i = 0; i < assessments.size(); i++) {
        toplam = toplam + assessments[i]->getWeight();
    }

    if (toplam + a->getWeight() > 100.0 + 1e-6) {
        throw std::runtime_error("Toplam agirlik 100'u gecemez.");
    }

    assessments.push_back(a);
}

bool Course::hasStudent(int studentID) const {
    for (const Enrollment& e : enrollments) {
        if (e.getStudent() != nullptr && e.getStudent()->getID() == studentID) {
            return true;
        }
    }
    return false;
}

// notlandirma politikasi degistirme
void Course::setPolicy(GradingPolicy* p) {
    if (status != CourseStatus::Open) {
        throw std::runtime_error("Politika sadece ders Open iken degistirilebilir.");
    }
    if (p == nullptr) {
        throw std::invalid_argument("Gecersiz politika.");
    }
    policy = p;
}

// ogrenci kaydetme
void Course::enroll(Student* s) {
    if (status != CourseStatus::Open) {
        throw std::runtime_error("Ders acik degilken kayit yapilamaz.");
    }
    if (s == nullptr) {
        throw std::invalid_argument("Gecersiz ogrenci.");
    }
    if (enrollments.size() >= static_cast<std::size_t>(capacity)) {
        throw std::runtime_error("Dersin kapasitesi dolu.");
    }

    // ayni ogrenci var mi diye bakiyoruz
    for (std::size_t i = 0; i < enrollments.size(); i++) {
        if (enrollments[i].getStudent()->getID() == s->getID()) {
            throw std::runtime_error("Bu ogrenci zaten kayitli.");
        }
    }

    Enrollment yeniKayit(s);
    enrollments.push_back(yeniKayit);
}

// ogrenciyi dersten silme
void Course::drop(int studentID) {
    if (status != CourseStatus::Open) {
        throw std::runtime_error("Ders birakmak icin dersin Open olmasi lazim.");
    }

    for (std::size_t i = 0; i < enrollments.size(); i++) {
        if (enrollments[i].getStudent()->getID() == studentID) {
            enrollments.erase(enrollments.begin() + i);
            return;
        }
    }

    throw std::runtime_error("Ogrenci bulunamadi.");
}

// open -> grading gecisi
void Course::startGrading() {
    if (status != CourseStatus::Open) {
        throw std::runtime_error("Not girisi sadece Open durumunda baslatilabilir.");
    }

    double toplam = 0.0;
    for (std::size_t i = 0; i < assessments.size(); i++) {
        toplam = toplam + assessments[i]->getWeight();
    }

    if (std::fabs(toplam - 100.0) > 1e-6) {
        throw std::runtime_error("Agirliklarin toplami tam 100 olmali.");
    }
    if (policy == nullptr) {
        throw std::runtime_error("Once notlandirma politikasi secilmeli.");
    }

    status = CourseStatus::Grading;
}

// not girme
void Course::enterScore(int studentID, int index, double score) {
    if (status != CourseStatus::Grading) {
        throw std::runtime_error("Not sadece Grading durumundayken girilebilir.");
    }
    if (index < 0 || static_cast<std::size_t>(index) >= assessments.size()) {
        throw std::out_of_range("Gecersiz degerlendirme sirasi.");
    }

    // not gecerli mi diye kontrol
    assessments[index]->validateScore(score);

    for (std::size_t i = 0; i < enrollments.size(); i++) {
        if (enrollments[i].getStudent()->getID() == studentID) {
            enrollments[i].setScore(index, score);
            return;
        }
    }

    throw std::runtime_error("Ogrenci bulunamadi.");
}

// notlari kesinlestirme (grading -> finalized)
void Course::finalizeGrades() {
    if (status != CourseStatus::Grading) {
        throw std::runtime_error("Notlar sadece Grading durumunda kesinlestirilebilir.");
    }
    if (policy == nullptr) {
        throw std::runtime_error("Notlandirma politikasi yok.");
    }

    for (std::size_t i = 0; i < enrollments.size(); i++) {
        std::vector<double> notlar = enrollments[i].getScores();
        if (notlar.size() < assessments.size()) {
            throw std::runtime_error("Tum ogrencilerin butun notlari girilmeden kesinlestirme yapilamaz.");
        }

        double ort = enrollments[i].calculateAverage(assessments);

        // barajdan kalan var mi kontrolu
        bool gecti = true;
        for (std::size_t j = 0; j < assessments.size(); j++) {
            double notDegeri = notlar[j];

            if (assessments[j]->isPassing(notDegeri) == false) {
                gecti = false;
                break;
            }
        }

        std::string harf = policy->letterFor(ort, gecti);
        enrollments[i].setLetterGrade(harf);
    }

    status = CourseStatus::Finalized;
}

// not listesini ekrana yazdirma
void Course::printGradeList() const {
    std::string durum = "Acik";
    if (status == CourseStatus::Grading) {
        durum = "Not Girisi";
    } else if (status == CourseStatus::Finalized) {
        durum = "Kesinlesti";
    }

    std::cout << courseID << " " << name << " (" << durum << ")" << std::endl;
    std::cout << "No\tAd Soyad\t";
    for (std::size_t i = 0; i < assessments.size(); i++) {
        std::cout << assessments[i]->getName() << "\t";
    }
    std::cout << "Ortalama\tHarf" << std::endl;

    std::cout << std::fixed << std::setprecision(2);
    for (std::size_t i = 0; i < enrollments.size(); i++) {
        Student* ogr = enrollments[i].getStudent();
        std::cout << ogr->getID() << "\t" << ogr->getName() << "\t";

        std::vector<double> notlar = enrollments[i].getScores();
        for (std::size_t j = 0; j < assessments.size(); j++) {
            double notDegeri = 0.0;
            if (j < notlar.size()) {
                notDegeri = notlar[j];
            }
            std::cout << notDegeri << "\t";
        }

        std::cout << enrollments[i].getAverage() << "\t\t" << enrollments[i].getLetterGrade() << std::endl;
    }
}

// ders bilgilerini yazdirma
void Course::printProperties() const {
    std::string durum = "Open";
    if (status == CourseStatus::Grading) {
        durum = "Grading";
    } else if (status == CourseStatus::Finalized) {
        durum = "Finalized";
    }

    std::cout << "\nDers ID: " << courseID << std::endl;
    std::cout << "Ders Adi: " << name << std::endl;
    std::cout << "Kredi: " << credits << std::endl;
    std::cout << "Kapasite: " << enrollments.size() << "/" << capacity << std::endl;
    std::cout << "Durum: " << durum << std::endl;
}

bool Course::printStudentGrades(int studentID) const {
    for (std::size_t i = 0; i < enrollments.size(); ++i) {
        Student* ogr = enrollments[i].getStudent();
        if (ogr != nullptr && ogr->getID() == studentID) {
            std::cout << courseID << " - " << name << " | ";

            const std::vector<double>& notlar = enrollments[i].getScores();
            for (std::size_t j = 0; j < assessments.size(); ++j) {
                double notDegeri = (j < notlar.size()) ? notlar[j] : 0.0;
                std::cout << assessments[j]->getName() << ": " << notDegeri << " | ";
            }

            std::cout << std::fixed << std::setprecision(2)
                      << "Ortalama: " << enrollments[i].getAverage()
                      << " | Harf: " << enrollments[i].getLetterGrade() << std::endl;
            return true;
        }
    }
    return false;
}

std::size_t Course::getAssessmentCount() const {
    return assessments.size();
}

std::string Course::getAssessmentName(std::size_t index) const {
    if (index >= assessments.size() || assessments[index] == nullptr) {
        return "";
    }
    return assessments[index]->getName();
}
