// Yazan: Nisanur Kaya
// Tarih: 24.12.2026
// Assessment: Exam, Homework ve Project icin abstract base class

#ifndef ASSESSMENT_H
#define ASSESSMENT_H

#include <string>

class Assessment {
private:
    std::string name;   // degerlendirmenin adi (ornegin Midterm)
    double weight;      // ortalamadaki yuzdesi, 0'dan buyuk olmali

public:
    Assessment(const std::string& name, double weight);
    virtual ~Assessment() = default;

    std::string getName() const;
    double getWeight() const;

    // Alt class'lar bunlari yazmak zorunda
    virtual double getMaxScore() const = 0;
    virtual double contribution(double score) const = 0;

    // Not 0 ile getMaxScore() arasinda degilse exception firlatir
    void validateScore(double score) const;

    // Varsayilan olarak true; Exam bunu degistirecek
    virtual bool isPassing(double score) const;
};

#endif
