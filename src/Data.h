#pragma once

#include <string>

// Data kalendarzowa. Obiekt zawsze zawiera poprawną datę:
// konstruktor rzuca BladDanych np. dla 30 lutego.
class Data {
public:
    Data(int rok, int miesiac, int dzien);

    // Wczytuje datę z tekstu "RRRR-MM-DD" albo "DD.MM.RRRR".
    static Data zTekstu(const std::string& tekst);
    // Dzisiejsza data według zegara komputera.
    static Data dzisiaj();

    static bool czyPrzestepny(int rok);
    static int dniWMiesiacu(int rok, int miesiac);

    int rok() const { return rok_; }
    int miesiac() const { return miesiac_; }
    int dzien() const { return dzien_; }

    // Tekst w formacie "RRRR-MM-DD".
    std::string tekst() const;

    // Data przesunięta o podaną liczbę dni (dni >= 0).
    Data poDniach(int dni) const;
    // Data przesunięta o podaną liczbę miesięcy. Gdy dnia nie ma
    // w docelowym miesiącu, wybiera ostatni dzień (31.01 + 1 miesiąc = 28.02).
    Data poMiesiacach(int miesiace) const;

    bool operator==(const Data& inna) const { return klucz() == inna.klucz(); }
    bool operator!=(const Data& inna) const { return klucz() != inna.klucz(); }
    bool operator<(const Data& inna) const { return klucz() < inna.klucz(); }
    bool operator<=(const Data& inna) const { return klucz() <= inna.klucz(); }
    bool operator>(const Data& inna) const { return klucz() > inna.klucz(); }
    bool operator>=(const Data& inna) const { return klucz() >= inna.klucz(); }

private:
    // Liczba RRRRMMDD - pozwala porównywać daty zwykłym porównaniem liczb.
    int klucz() const { return rok_ * 10000 + miesiac_ * 100 + dzien_; }

    int rok_;
    int miesiac_;
    int dzien_;
};
