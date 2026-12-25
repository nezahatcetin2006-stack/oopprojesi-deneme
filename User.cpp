/*
- Yazar: Zehra Sodaci
- Tarih: 24.12.2026
- Aciklama: User sinifi metotlari.
 */
#include "User.h"
#include <cstdint>
#include <iomanip>
#include <sstream>
using namespace std;

namespace {
    string hashPassword(const string& plain) {
        const uint64_t offsetBasis = 14695981039346656037ULL;
        const uint64_t prime = 1099511628211ULL;
        uint64_t hash = offsetBasis;

        for (unsigned char ch : plain) {
            hash ^= static_cast<uint64_t>(ch);
            hash *= prime;
        }

        ostringstream oss;
        oss << hex << nouppercase << setfill('0') << setw(16) << hash;
        return oss.str();
    }
}

User::User(int userID, const string& name,
           const string& username, const string& password)
    : userID(userID), name(name), username(username), passwordHash(hashPassword(password)) {}

int User::getID() const {
    return userID;
}

bool User::checkAccount(const string& user, const string& pass) const {
    return (username == user && passwordHash == hashPassword(pass));
}
