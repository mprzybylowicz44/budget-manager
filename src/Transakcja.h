#pragma once

#include "Data.h"
#include "Kwota.h"
#include "Typy.h"

#include <string>

// Klasa bazowa: to, co mają wspólnego wszystkie transakcje.
// Jest abstrakcyjna (ma metodę czysto wirtualną), więc nie da się
// utworzyć "samej" transakcji - tylko jednorazową albo cykliczną.
class Transakcja {
public:
    Transakcja(TypTransakcji typ, Grosze kwota, std::string opis, Kategoria kategoria);
    virtual ~Transakcja() = default;

    TypTransakcji typ() const { return typ_; }
    Grosze kwota() const { return kwota_; }
    const std::string& opis() const { return opis_; }
    Kategoria kategoria() const { return kategoria_; }

    // Wpływ na saldo: przychód dodatni, wydatek ujemny.
    Grosze wplywNaSaldo() const;

    // Opis terminu - każda klasa pochodna podaje własny (polimorfizm).
    virtual std::string opisTerminu() const = 0;

private:
    TypTransakcji typ_;
    Grosze kwota_;
    std::string opis_;
    Kategoria kategoria_;
};

// Pojedynczy przychód albo wydatek z konkretną datą.
class TransakcjaJednorazowa : public Transakcja {
public:
    TransakcjaJednorazowa(TypTransakcji typ, Grosze kwota, std::string opis, Kategoria kategoria,
                          Data data);

    const Data& data() const { return data_; }
    std::string opisTerminu() const override;

private:
    Data data_;
};

// Stały przychód lub wydatek powtarzany co tydzień, miesiąc albo rok.
class TransakcjaCykliczna : public Transakcja {
public:
    TransakcjaCykliczna(TypTransakcji typ, Grosze kwota, std::string opis, Kategoria kategoria,
                        Czestotliwosc czestotliwosc, Data pierwszaPlatnosc);

    // Wersja do wczytywania z pliku: dzienBazowy to dzień miesiąca z pierwszej
    // płatności. Pamiętamy go, żeby płatność z 31. dnia po lutym (28.)
    // wróciła na 31., a nie została na 28. na zawsze.
    TransakcjaCykliczna(TypTransakcji typ, Grosze kwota, std::string opis, Kategoria kategoria,
                        Czestotliwosc czestotliwosc, Data nastepnaPlatnosc, int dzienBazowy);

    Czestotliwosc czestotliwosc() const { return czestotliwosc_; }
    const Data& nastepnaPlatnosc() const { return nastepna_; }
    int dzienBazowy() const { return dzienBazowy_; }

    // Czy termin płatności już nadszedł.
    bool czyWymagalna(const Data& dzisiaj) const { return nastepna_ <= dzisiaj; }

    // Tworzy transakcję jednorazową z bieżącym terminem płatności
    // i przesuwa termin na następny.
    TransakcjaJednorazowa zaksieguj();

    std::string opisTerminu() const override;

private:
    Data obliczKolejnyTermin() const;

    Czestotliwosc czestotliwosc_;
    Data nastepna_;
    int dzienBazowy_;
};
