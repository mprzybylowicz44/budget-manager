#pragma once

#include "Data.h"
#include "Kwota.h"
#include "Typy.h"

#include <string>

// Klasa bazowa: to, co mają wspólnego wszystkie transakcje.
// Jest abstrakcyjna (ma metodę czysto wirtualną), więc nie da się
// utworzyć "samej" transakcji - tylko konkretny jej rodzaj (np. jednorazową).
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
