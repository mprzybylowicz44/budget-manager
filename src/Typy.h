#pragma once

#include <string>
#include <vector>

// Typy wyliczeniowe (enum class) - zamknięte listy możliwych wartości.

enum class TypTransakcji { Przychod, Wydatek };

enum class Kategoria { Jedzenie, Rachunki, Rozrywka, Zdrowie, Wynagrodzenie, Inne };

enum class Czestotliwosc { Tygodniowo, Miesiecznie, Rocznie };

// Nazwy do wyświetlania i zapisu w pliku.
std::string nazwa(TypTransakcji typ);
std::string nazwa(Kategoria kategoria);
std::string nazwa(Czestotliwosc czestotliwosc);

// Wszystkie wartości danego typu, np. do wyświetlenia listy wyboru.
const std::vector<TypTransakcji>& wszystkieTypy();
const std::vector<Kategoria>& wszystkieKategorie();
const std::vector<Czestotliwosc>& wszystkieCzestotliwosci();

// Zamiana nazwy z powrotem na wartość (przy wczytywaniu pliku). Rzuca BladDanych.
TypTransakcji typZNazwy(const std::string& tekst);
Kategoria kategoriaZNazwy(const std::string& tekst);
Czestotliwosc czestotliwoscZNazwy(const std::string& tekst);
