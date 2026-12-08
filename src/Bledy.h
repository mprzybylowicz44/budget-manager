#pragma once

#include <stdexcept>
#include <string>

// Błąd w danych (np. ujemna kwota, zła data, uszkodzony plik).
// Klasy modelu rzucają ten wyjątek, a interfejs go łapie i pokazuje
// użytkownikowi komunikat zamiast kończyć program.
class BladDanych : public std::runtime_error {
public:
    explicit BladDanych(const std::string& komunikat) : std::runtime_error(komunikat) {}
};
