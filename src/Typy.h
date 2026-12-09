#pragma once

#include <string>
#include <vector>

// Typy wyliczeniowe (enum class) - zamknięte listy możliwych wartości.

enum class TypTransakcji { Przychod, Wydatek };

enum class Kategoria { Jedzenie, Rachunki, Rozrywka, Zdrowie, Wynagrodzenie, Inne };

// Nazwy do wyświetlania i zapisu w pliku.
std::string nazwa(TypTransakcji typ);
std::string nazwa(Kategoria kategoria);

// Wszystkie wartości danego typu, np. do wyświetlenia listy wyboru.
const std::vector<TypTransakcji>& wszystkieTypy();
const std::vector<Kategoria>& wszystkieKategorie();
