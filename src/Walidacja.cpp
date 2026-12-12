#include "Walidacja.h"

#include "Bledy.h"

namespace {
const std::size_t MAKS_DLUGOSC_TEKSTU = 60;
}

std::string przytnij(const std::string& tekst) {
    std::string s = tekst;
    const std::string bom = "\xEF\xBB\xBF";
    if (s.compare(0, bom.size(), bom) == 0) {
        s.erase(0, bom.size());
    }
    const char* biale = " \t\r\n";
    std::size_t poczatek = s.find_first_not_of(biale);
    if (poczatek == std::string::npos) {
        return "";
    }
    std::size_t koniec = s.find_last_not_of(biale);
    return s.substr(poczatek, koniec - poczatek + 1);
}

std::string sprawdzTekst(const std::string& tekst, const std::string& pole) {
    std::string s = przytnij(tekst);
    if (s.empty()) {
        throw BladDanych("Pole \"" + pole + "\" nie moze byc puste.");
    }
    if (s.size() > MAKS_DLUGOSC_TEKSTU) {
        throw BladDanych("Pole \"" + pole + "\" moze miec najwyzej " +
                         std::to_string(MAKS_DLUGOSC_TEKSTU) + " znakow.");
    }
    if (s.find('|') != std::string::npos) {
        throw BladDanych("Pole \"" + pole + "\" nie moze zawierac znaku |.");
    }
    return s;
}

Grosze sprawdzKwoteDodatnia(Grosze kwota, const std::string& pole) {
    if (kwota < 0) {
        throw BladDanych(pole + ": kwota nie moze byc ujemna.");
    }
    if (kwota == 0) {
        throw BladDanych(pole + ": kwota musi byc wieksza od zera.");
    }
    return kwota;
}

Grosze sprawdzKwoteNieujemna(Grosze kwota, const std::string& pole) {
    if (kwota < 0) {
        throw BladDanych(pole + ": kwota nie moze byc ujemna.");
    }
    return kwota;
}
