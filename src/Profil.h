#pragma once

#include "Kwota.h"

#include <string>

// Profil użytkownika z podstawowymi danymi budżetu.
class Profil {
public:
    Profil(std::string imie, Grosze saldoPoczatkowe, Grosze miesiecznyLimit);

    const std::string& imie() const { return imie_; }
    // Pieniądze, które użytkownik miał na start (przed pierwszą transakcją).
    Grosze saldoPoczatkowe() const { return saldoPoczatkowe_; }
    // Limit wydatków w miesiącu; 0 oznacza brak limitu.
    Grosze miesiecznyLimit() const { return miesiecznyLimit_; }

    // Edycja profilu - każda metoda sprawdza dane i rzuca BladDanych.
    void ustawImie(const std::string& imie);
    void ustawSaldoPoczatkowe(Grosze saldo);
    void ustawMiesiecznyLimit(Grosze limit);

private:
    std::string imie_;
    Grosze saldoPoczatkowe_;
    Grosze miesiecznyLimit_;
};
