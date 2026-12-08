#pragma once

#include <string>

// Kwoty trzymamy w groszach jako liczby całkowite. Typ double nie zapisuje
// dokładnie np. 0.10, więc sumy wychodziłyby np. 0.30000000000000004.
using Grosze = long long;

// Zamienia tekst ("12", "12.5", "12,50") na grosze.
// Rzuca BladDanych, gdy tekst nie jest kwotą, jest ujemny,
// ma więcej niż 2 miejsca po przecinku albo jest za duży.
Grosze parsujKwote(const std::string& tekst);

// Zamienia grosze na tekst z dwoma miejscami po kropce, np. 1250 -> "12.50".
std::string formatujKwote(Grosze kwota);
