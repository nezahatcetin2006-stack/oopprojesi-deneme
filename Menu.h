/*
 * Yazar: Zehra Sodaci
 * Tarih: 24.12.2026
 * Aciklama: Ana menu sinifi tanimi.
 */
#ifndef MENU_H
#define MENU_H

#include <string>

class Department; // Forward declaration

class Menu {
private:
    std::string title;

    static int readInt(const std::string& prompt);

public:
    explicit Menu(const std::string& title);
    void run(Department& dept);
};

#endif // MENU_H
