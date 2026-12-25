// Yazar: Zehra Sodaci
// Tarih: 25.12.2026
// Aciklama: Menu sinifi metotlari.

#include "Menu.h"
#include "Department.h"
#include "User.h"
#include <iostream>
#include <limits>
#include <string>

Menu::Menu(const std::string& title)
    : title(title) {}

int Menu::readInt(const std::string& prompt) {
    int value = -1;
    std::cout << prompt;
    if (!(std::cin >> value)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        return -1;
    }
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    return value;
}

void Menu::run(Department& dept) {
    while (true) {
        std::cout << "\n=== " << title << " ===\n";
        std::cout << "1. Giris Yap\n";
        std::cout << "0. Cikis\n";

        int secim = readInt("Seciminiz: ");

        if (secim == 0) {
            std::cout << "Programdan cikiliyor.\n";
            break;
        }

        if (secim == 1) {
            std::string username;
            std::string password;

            std::cout << "Kullanici adi: ";
            std::getline(std::cin, username);
            std::cout << "Sifre: ";
            std::getline(std::cin, password);

            User* aktifKullanici = dept.login(username, password);
            if (aktifKullanici == nullptr) {
                std::cout << "Hatali kullanici adi veya sifre.\n";
                continue;
            }

            std::cout << "\nHos geldiniz, " << aktifKullanici->getName()
                      << " (" << aktifKullanici->getRole() << ")\n";
            aktifKullanici->showMenu(dept);
        } else {
            std::cout << "Gecersiz secim.\n";
        }
    }
}
