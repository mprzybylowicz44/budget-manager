#pragma once

#include "Kwota.h"

#include <string>

// Wspólne funkcje sprawdzające dane. Używają ich wszystkie klasy modelu,
// więc reguły (np. "kwota nie może być ujemna") są w jednym miejscu.

// Usuwa spacje z początku i końca oraz niewidoczny znak BOM,
// który dokleja np. PowerShell przy przekazywaniu danych do programu.
std::string przytnij(const std::string& tekst);

// Zwraca przycięty tekst albo rzuca BladDanych, gdy jest pusty, za długi
// lub zawiera znak '|' (używany jako separator w pliku z danymi).
std::string sprawdzTekst(const std::string& tekst, const std::string& pole);

// Zwraca kwotę albo rzuca BladDanych, gdy nie jest większa od zera.
Grosze sprawdzKwoteDodatnia(Grosze kwota, const std::string& pole);

// Zwraca kwotę albo rzuca BladDanych, gdy jest ujemna (zero jest dozwolone).
Grosze sprawdzKwoteNieujemna(Grosze kwota, const std::string& pole);
