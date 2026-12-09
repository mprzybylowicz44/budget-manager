#include "Transakcja.h"

#include "Walidacja.h"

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
