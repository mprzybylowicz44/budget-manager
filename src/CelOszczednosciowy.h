#pragma once

#include "Kwota.h"

#include <string>

// Cel finansowy, np. "Wakacje" za 3000 zł, do którego robi się wpłaty.
class CelOszczednosciowy {
public:
    CelOszczednosciowy(std::string nazwa, Grosze kwotaDocelowa, Grosze zgromadzono = 0);

    const std::string& nazwa() const { return nazwa_; }
    Grosze kwotaDocelowa() const { return kwotaDocelowa_; }
    Grosze zgromadzono() const { return zgromadzono_; }

    Grosze pozostalo() const { return kwotaDocelowa_ - zgromadzono_; }
    double postepProcent() const;
    bool czyOsiagniety() const { return zgromadzono_ >= kwotaDocelowa_; }

    // Wpłata na cel. Rzuca BladDanych, gdy kwota nie jest dodatnia,
    // cel jest już osiągnięty albo wpłata przekracza brakującą kwotę.
    void wplac(Grosze kwota);

private:
    std::string nazwa_;
    Grosze kwotaDocelowa_;
    Grosze zgromadzono_;
};
