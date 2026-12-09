#pragma once

#include "Data.h"
#include "Profil.h"
#include "Transakcja.h"

#include <cstddef>
#include <optional>
#include <utility>
#include <vector>

// Główna klasa modelu: przechowuje profil i transakcje
// oraz wylicza sumy i saldo. Nie wie nic o konsoli ani o plikach.
class Budzet {
public:
    // ----- Profil -----
    bool maProfil() const { return profil_.has_value(); }
    const Profil& profil() const;
    Profil& profil();
    void utworzProfil(Profil profil);

    // ----- Transakcje jednorazowe (lista posortowana po dacie) -----
    const std::vector<TransakcjaJednorazowa>& transakcje() const { return transakcje_; }
    void dodajTransakcje(TransakcjaJednorazowa transakcja);
    void usunTransakcje(std::size_t indeks);

    // ----- Analiza -----
    Grosze sumaPrzychodow() const;
    Grosze sumaWydatkow() const;
    // saldo = saldo początkowe + przychody - wydatki
    Grosze saldo() const;

private:
    static void sprawdzIndeks(std::size_t indeks, std::size_t rozmiar, const char* czego);

    std::optional<Profil> profil_;
    std::vector<TransakcjaJednorazowa> transakcje_;
};
