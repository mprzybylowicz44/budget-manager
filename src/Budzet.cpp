#include "Budzet.h"

#include "Bledy.h"

#include <algorithm>
#include <map>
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

void Budzet::dodajCykliczna(TransakcjaCykliczna transakcja) {
    cykliczne_.push_back(std::move(transakcja));
}

void Budzet::usunCykliczna(std::size_t indeks) {
    sprawdzIndeks(indeks, cykliczne_.size(), "transakcji cyklicznej");
    cykliczne_.erase(cykliczne_.begin() + static_cast<std::ptrdiff_t>(indeks));
}

int Budzet::zaksiegujCykliczne(const Data& dzisiaj) {
    // Bezpiecznik: przy bardzo starej dacie początkowej nie księgujemy w nieskończoność.
    const int MAKS_NA_POZYCJE = 1000;
    int licznik = 0;
    for (TransakcjaCykliczna& cykliczna : cykliczne_) {
        int ile = 0;
        while (cykliczna.czyWymagalna(dzisiaj) && ile < MAKS_NA_POZYCJE) {
            dodajTransakcje(cykliczna.zaksieguj());
            ++ile;
        }
        licznik += ile;
    }
    return licznik;
}

void Budzet::dodajCel(CelOszczednosciowy cel) {
    cele_.push_back(std::move(cel));
}

void Budzet::wplacNaCel(std::size_t indeks, Grosze kwota) {
    sprawdzIndeks(indeks, cele_.size(), "celu");
    if (kwota > saldo()) {
        throw BladDanych("Za malo srodkow: aktualne saldo to " + formatujKwote(saldo()) + " zl.");
    }
    cele_[indeks].wplac(kwota);
}

void Budzet::usunCel(std::size_t indeks) {
    sprawdzIndeks(indeks, cele_.size(), "celu");
    cele_.erase(cele_.begin() + static_cast<std::ptrdiff_t>(indeks));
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

Grosze Budzet::sumaOdlozonaNaCele() const {
    Grosze suma = 0;
    for (const CelOszczednosciowy& cel : cele_) {
        suma += cel.zgromadzono();
    }
    return suma;
}

Grosze Budzet::saldo() const {
    Grosze poczatkowe = profil_ ? profil_->saldoPoczatkowe() : 0;
    return poczatkowe + sumaPrzychodow() - sumaWydatkow() - sumaOdlozonaNaCele();
}

Podsumowanie Budzet::podsumowanie(const Data& dzisiaj) const {
    Podsumowanie p;
    p.saldoPoczatkowe = profil_ ? profil_->saldoPoczatkowe() : 0;
    p.miesiecznyLimit = profil_ ? profil_->miesiecznyLimit() : 0;
    p.przychody = sumaPrzychodow();
    p.wydatki = sumaWydatkow();
    p.odlozoneNaCele = sumaOdlozonaNaCele();
    p.saldo = saldo();
    p.liczbaTransakcji = transakcje_.size();
    p.liczbaCelow = cele_.size();

    std::map<Kategoria, Grosze> wgKategorii;
    for (const TransakcjaJednorazowa& t : transakcje_) {
        if (t.typ() != TypTransakcji::Wydatek) {
            continue;
        }
        wgKategorii[t.kategoria()] += t.kwota();
        if (t.data().rok() == dzisiaj.rok() && t.data().miesiac() == dzisiaj.miesiac()) {
            p.wydatkiWMiesiacu += t.kwota();
        }
    }
    for (Kategoria k : wszystkieKategorie()) {
        auto znaleziona = wgKategorii.find(k);
        if (znaleziona != wgKategorii.end()) {
            p.wydatkiWgKategorii.emplace_back(k, znaleziona->second);
        }
    }

    for (const CelOszczednosciowy& cel : cele_) {
        if (cel.czyOsiagniety()) {
            ++p.celeOsiagniete;
        }
    }
    return p;
}

void Budzet::sprawdzIndeks(std::size_t indeks, std::size_t rozmiar, const char* czego) {
    if (indeks >= rozmiar) {
        throw BladDanych(std::string("Nie ma ") + czego + " o numerze " +
                         std::to_string(indeks + 1) + ".");
    }
}
