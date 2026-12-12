#include "PlikBudzetu.h"

#include "Bledy.h"

#include <filesystem>
#include <fstream>
#include <vector>

namespace {

const char* const NAGLOWEK = "BUDZET|1";

std::vector<std::string> podziel(const std::string& linia) {
    std::vector<std::string> pola;
    std::string pole;
    for (char c : linia) {
        if (c == '|') {
            pola.push_back(pole);
            pole.clear();
        } else {
            pole += c;
        }
    }
    pola.push_back(pole);
    return pola;
}

long long naLiczbe(const std::string& tekst) {
    try {
        std::size_t przeczytane = 0;
        long long wynik = std::stoll(tekst, &przeczytane);
        if (przeczytane != tekst.size()) {
            throw BladDanych("niepoprawna liczba: " + tekst);
        }
        return wynik;
    } catch (const std::logic_error&) {  // stoll rzuca invalid_argument / out_of_range
        throw BladDanych("niepoprawna liczba: " + tekst);
    }
}

}  // namespace

void PlikBudzetu::zapisz(const Budzet& budzet, const std::string& sciezka) {
    const std::string tymczasowy = sciezka + ".tmp";
    {
        std::ofstream plik(tymczasowy, std::ios::trunc);
        if (!plik) {
            throw BladDanych("Nie mozna otworzyc pliku do zapisu: " + tymczasowy);
        }
        plik << NAGLOWEK << "\n";
        if (budzet.maProfil()) {
            const Profil& p = budzet.profil();
            plik << "PROFIL|" << p.saldoPoczatkowe() << "|" << p.miesiecznyLimit() << "|"
                 << p.imie() << "\n";
        }
        for (const TransakcjaJednorazowa& t : budzet.transakcje()) {
            plik << "T|" << nazwa(t.typ()) << "|" << t.kwota() << "|" << nazwa(t.kategoria())
                 << "|" << t.data().tekst() << "|" << t.opis() << "\n";
        }
        for (const TransakcjaCykliczna& c : budzet.cykliczne()) {
            plik << "C|" << nazwa(c.typ()) << "|" << c.kwota() << "|" << nazwa(c.kategoria())
                 << "|" << nazwa(c.czestotliwosc()) << "|" << c.nastepnaPlatnosc().tekst() << "|"
                 << c.dzienBazowy() << "|" << c.opis() << "\n";
        }
        for (const CelOszczednosciowy& cel : budzet.cele()) {
            plik << "CEL|" << cel.kwotaDocelowa() << "|" << cel.zgromadzono() << "|" << cel.nazwa()
                 << "\n";
        }
        if (!plik) {
            throw BladDanych("Blad podczas zapisu pliku: " + tymczasowy);
        }
    }  // tu plik się zamyka

    std::error_code blad;
    std::filesystem::rename(tymczasowy, sciezka, blad);  // podmienia istniejący plik
    if (blad) {
        throw BladDanych("Nie mozna zapisac pliku " + sciezka + ": " + blad.message());
    }
}

Budzet PlikBudzetu::wczytaj(const std::string& sciezka) {
    Budzet budzet;
    if (!std::filesystem::exists(sciezka)) {
        return budzet;  // pierwszy start programu
    }
    std::ifstream plik(sciezka);
    if (!plik) {
        throw BladDanych("Nie mozna otworzyc pliku: " + sciezka);
    }

    std::string linia;
    int numer = 0;
    while (std::getline(plik, linia)) {
        ++numer;
        if (!linia.empty() && linia.back() == '\r') {
            linia.pop_back();
        }
        if (numer == 1) {
            if (linia != NAGLOWEK) {
                throw BladDanych("Plik " + sciezka + " nie jest plikiem budzetu.");
            }
            continue;
        }
        if (linia.empty()) {
            continue;
        }

        try {
            std::vector<std::string> p = podziel(linia);
            const std::string& rodzaj = p[0];
            if (rodzaj == "PROFIL" && p.size() == 4) {
                budzet.utworzProfil(Profil(p[3], naLiczbe(p[1]), naLiczbe(p[2])));
            } else if (rodzaj == "T" && p.size() == 6) {
                budzet.dodajTransakcje(TransakcjaJednorazowa(typZNazwy(p[1]), naLiczbe(p[2]), p[5],
                                                             kategoriaZNazwy(p[3]),
                                                             Data::zTekstu(p[4])));
            } else if (rodzaj == "C" && p.size() == 8) {
                budzet.dodajCykliczna(TransakcjaCykliczna(
                    typZNazwy(p[1]), naLiczbe(p[2]), p[7], kategoriaZNazwy(p[3]),
                    czestotliwoscZNazwy(p[4]), Data::zTekstu(p[5]),
                    static_cast<int>(naLiczbe(p[6]))));
            } else if (rodzaj == "CEL" && p.size() == 4) {
                budzet.dodajCel(CelOszczednosciowy(p[3], naLiczbe(p[1]), naLiczbe(p[2])));
            } else {
                throw BladDanych("nieznany wpis");
            }
        } catch (const BladDanych& e) {
            throw BladDanych("Uszkodzony plik " + sciezka + ", linia " + std::to_string(numer) +
                             ": " + e.what());
        }
    }
    if (numer == 0) {
        throw BladDanych("Plik " + sciezka + " jest pusty.");
    }
    return budzet;
}
