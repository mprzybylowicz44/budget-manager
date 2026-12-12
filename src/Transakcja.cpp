#include "Transakcja.h"

#include "Bledy.h"
#include "Walidacja.h"

#include <algorithm>
#include <utility>

// ----- Transakcja -----

Transakcja::Transakcja(TypTransakcji typ, Grosze kwota, std::string opis, Kategoria kategoria)
    : typ_(typ),
      kwota_(sprawdzKwoteDodatnia(kwota, "Kwota transakcji")),
      opis_(sprawdzTekst(opis, "Opis")),
      kategoria_(kategoria) {}

Grosze Transakcja::wplywNaSaldo() const {
    return typ_ == TypTransakcji::Przychod ? kwota_ : -kwota_;
}

// ----- TransakcjaJednorazowa -----

TransakcjaJednorazowa::TransakcjaJednorazowa(TypTransakcji typ, Grosze kwota, std::string opis,
                                             Kategoria kategoria, Data data)
    : Transakcja(typ, kwota, std::move(opis), kategoria), data_(data) {}

std::string TransakcjaJednorazowa::opisTerminu() const {
    return data_.tekst();
}

// ----- TransakcjaCykliczna -----

TransakcjaCykliczna::TransakcjaCykliczna(TypTransakcji typ, Grosze kwota, std::string opis,
                                         Kategoria kategoria, Czestotliwosc czestotliwosc,
                                         Data pierwszaPlatnosc)
    : TransakcjaCykliczna(typ, kwota, std::move(opis), kategoria, czestotliwosc, pierwszaPlatnosc,
                          pierwszaPlatnosc.dzien()) {}

TransakcjaCykliczna::TransakcjaCykliczna(TypTransakcji typ, Grosze kwota, std::string opis,
                                         Kategoria kategoria, Czestotliwosc czestotliwosc,
                                         Data nastepnaPlatnosc, int dzienBazowy)
    : Transakcja(typ, kwota, std::move(opis), kategoria),
      czestotliwosc_(czestotliwosc),
      nastepna_(nastepnaPlatnosc),
      dzienBazowy_(dzienBazowy) {
    if (dzienBazowy < 1 || dzienBazowy > 31) {
        throw BladDanych("Niepoprawny dzien platnosci: " + std::to_string(dzienBazowy));
    }
}

TransakcjaJednorazowa TransakcjaCykliczna::zaksieguj() {
    TransakcjaJednorazowa platnosc(typ(), kwota(), opis(), kategoria(), nastepna_);
    nastepna_ = obliczKolejnyTermin();
    return platnosc;
}

Data TransakcjaCykliczna::obliczKolejnyTermin() const {
    if (czestotliwosc_ == Czestotliwosc::Tygodniowo) {
        return nastepna_.poDniach(7);
    }
    int miesiace = czestotliwosc_ == Czestotliwosc::Miesiecznie ? 1 : 12;
    // Liczymy od 1. dnia miesiąca, a potem wracamy do dnia bazowego
    // (albo ostatniego dnia miesiąca, jeśli jest krótszy).
    Data miesiacDocelowy = Data(nastepna_.rok(), nastepna_.miesiac(), 1).poMiesiacach(miesiace);
    int dzien = std::min(dzienBazowy_,
                         Data::dniWMiesiacu(miesiacDocelowy.rok(), miesiacDocelowy.miesiac()));
    return Data(miesiacDocelowy.rok(), miesiacDocelowy.miesiac(), dzien);
}

std::string TransakcjaCykliczna::opisTerminu() const {
    return nazwa(czestotliwosc_) + ", nastepna: " + nastepna_.tekst();
}
