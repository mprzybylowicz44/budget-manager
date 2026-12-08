#include "Kwota.h"

#include "Bledy.h"

#include <cctype>

namespace {
// Górna granica kwoty: 1 miliard zł (w groszach). Chroni przed przepełnieniem.
const Grosze MAKS_KWOTA = 100000000000LL;
}  // namespace

Grosze parsujKwote(const std::string& tekst) {
    // Pomijamy spacje, żeby " 12.50 " też zadziałało.
    std::string s;
    for (char c : tekst) {
        if (c != ' ' && c != '\t' && c != '\r') {
            s += c;
        }
    }
    if (s.empty()) {
        throw BladDanych("Kwota nie moze byc pusta.");
    }
    if (s[0] == '-') {
        throw BladDanych("Kwota nie moze byc ujemna.");
    }
    if (s[0] == '+') {
        s.erase(0, 1);
    }

    Grosze zlote = 0;
    Grosze grosze = 0;
    int cyfryPoPrzecinku = 0;
    bool poPrzecinku = false;
    bool sacyfry = false;

    for (char c : s) {
        if (c == '.' || c == ',') {
            if (poPrzecinku) {
                throw BladDanych("Niepoprawna kwota: " + tekst);
            }
            poPrzecinku = true;
        } else if (std::isdigit(static_cast<unsigned char>(c))) {
            sacyfry = true;
            if (poPrzecinku) {
                if (++cyfryPoPrzecinku > 2) {
                    throw BladDanych("Kwota moze miec najwyzej 2 miejsca po przecinku.");
                }
                grosze = grosze * 10 + (c - '0');
            } else {
                zlote = zlote * 10 + (c - '0');
                if (zlote * 100 > MAKS_KWOTA) {
                    throw BladDanych("Kwota jest za duza.");
                }
            }
        } else {
            throw BladDanych("Niepoprawna kwota: " + tekst);
        }
    }
    if (!sacyfry) {
        throw BladDanych("Niepoprawna kwota: " + tekst);
    }
    if (cyfryPoPrzecinku == 1) {
        grosze *= 10;  // "12.5" oznacza 12 zł i 50 groszy
    }

    Grosze wynik = zlote * 100 + grosze;
    if (wynik > MAKS_KWOTA) {
        throw BladDanych("Kwota jest za duza.");
    }
    return wynik;
}

std::string formatujKwote(Grosze kwota) {
    std::string znak = kwota < 0 ? "-" : "";
    Grosze bezwzgledna = kwota < 0 ? -kwota : kwota;
    std::string grosze = std::to_string(bezwzgledna % 100);
    if (grosze.size() == 1) {
        grosze = "0" + grosze;
    }
    return znak + std::to_string(bezwzgledna / 100) + "." + grosze;
}
