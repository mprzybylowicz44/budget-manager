#pragma once

#include "Budzet.h"

#include <string>

// Zapis i odczyt budżetu w pliku tekstowym. Każda linia to jeden wpis,
// pola oddziela znak '|', np.:
//   BUDZET|1
//   PROFIL|100000|50000|Jan
//   T|wydatek|12050|jedzenie|2026-12-06|Zakupy
//   C|przychod|500000|wynagrodzenie|co miesiac|2026-12-10|10|Pensja
//   CEL|300000|50000|Wakacje
class PlikBudzetu {
public:
    // Zapisuje budżet. Najpierw do pliku tymczasowego, potem podmienia
    // właściwy - awaria w trakcie zapisu nie zniszczy starych danych.
    static void zapisz(const Budzet& budzet, const std::string& sciezka);

    // Wczytuje budżet. Gdy pliku nie ma, zwraca pusty budżet.
    // Gdy plik jest uszkodzony, rzuca BladDanych z numerem linii.
    static Budzet wczytaj(const std::string& sciezka);
};
