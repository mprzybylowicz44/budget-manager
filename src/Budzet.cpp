#include "Budzet.h"

#include "Bledy.h"

#include <algorithm>
#include <string>

const Profil& Budzet::profil() const {
    if (!profil_) {
        throw BladDanych("Brak profilu uzytkownika.");
    }
    return *profil_;
}

Profil& Budzet::profil() {
    if (!profil_) {
        throw BladDanych("Brak profilu uzytkownika.");
    }
    return *profil_;
}

void Budzet::utworzProfil(Profil profil) {
    profil_ = std::move(profil);
}

void Budzet::dodajTransakcje(TransakcjaJednorazowa transakcja) {
    // Wstawiamy w odpowiednie miejsce, żeby lista była zawsze posortowana po dacie.
    auto miejsce = std::upper_bound(
        transakcje_.begin(), transakcje_.end(), transakcja,
        [](const TransakcjaJednorazowa& a, const TransakcjaJednorazowa& b) {
            return a.data() < b.data();
        });
    transakcje_.insert(miejsce, std::move(transakcja));
}

void Budzet::usunTransakcje(std::size_t indeks) {
    sprawdzIndeks(indeks, transakcje_.size(), "transakcji");
    transakcje_.erase(transakcje_.begin() + static_cast<std::ptrdiff_t>(indeks));
}

Grosze Budzet::sumaPrzychodow() const {
    Grosze suma = 0;
    for (const TransakcjaJednorazowa& t : transakcje_) {
        if (t.typ() == TypTransakcji::Przychod) {
            suma += t.kwota();
        }
    }
    return suma;
}

Grosze Budzet::sumaWydatkow() const {
    Grosze suma = 0;
    for (const TransakcjaJednorazowa& t : transakcje_) {
        if (t.typ() == TypTransakcji::Wydatek) {
            suma += t.kwota();
        }
    }
    return suma;
}

Grosze Budzet::saldo() const {
    Grosze poczatkowe = profil_ ? profil_->saldoPoczatkowe() : 0;
    return poczatkowe + sumaPrzychodow() - sumaWydatkow();
}

void Budzet::sprawdzIndeks(std::size_t indeks, std::size_t rozmiar, const char* czego) {
    if (indeks >= rozmiar) {
        throw BladDanych(std::string("Nie ma ") + czego + " o numerze " +
                         std::to_string(indeks + 1) + ".");
    }
}
