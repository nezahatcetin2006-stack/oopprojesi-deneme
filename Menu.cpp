/*
- Yazar: Zehra Sodaci
- Tarih: 24.12.2026
- Aciklama: Ana menu metotlari ve giris/listeleme akisi.
 */
#include "Menu.h"
#include "Department.h"
#include "User.h"

#include <exception>
#include <iostream>
#include <limits>

using namespace std;

Menu::Menu(const string& title) : title(title) {}

int Menu::readInt(const string& prompt) {
    int value = 0;
    while (true) {
        cout << prompt;
        if (cin >> value) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return value;
        }
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Gecersiz giris. Lutfen bir sayi giriniz.\n";
    }
}

void Menu::run(Department& dept) {
    int secim = 0;

    do {
        cout << "\n=== " << title << " ===\n";
        cout << "1. Giris yap\n";
        cout << "2. Dersleri listele\n";
        cout << "3. Cikis\n";

        secim = readInt("Seciminiz: ");

        switch (secim) {
            case 1: {
                string kullaniciAdi, sifre;
                cout << "Kullanici adini giriniz: ";
                getline(cin, kullaniciAdi);
                cout << "Sifreyi giriniz: ";
                getline(cin, sifre);

                try {
                    User* aktifKullanici = dept.login(kullaniciAdi, sifre);
                    if (aktifKullanici != nullptr) {
                        aktifKullanici->printProperties();
                        aktifKullanici->showMenu(dept);
                        cout << "Oturum kapatildi.\n";
                    } else {
                        cout << "Kullanici adi veya sifre hatali.\n";
                    }
                } catch (const exception& ex) {
                    cout << "Giris hatasi: " << ex.what() << "\n";
                }
                break;
            }
            case 2: {
                // Department sinifina printCourses() veya getCourses() eklendiginde buradan cagrilir.
                dept.printCourses();
                break;
            }
            case 3:
                cout << "Cikis yapiliyor.\n";
                break;
            default:
                cout << "Gecersiz secim.\n";
                break;
        }
    } while (secim != 3);
}
