#include "Typy.h"

#include "Bledy.h"

std::string nazwa(TypTransakcji typ) {
    switch (typ) {
        case TypTransakcji::Przychod: return "przychod";
        case TypTransakcji::Wydatek: return "wydatek";
    }
    return "?";
}

std::string nazwa(Kategoria kategoria) {
    switch (kategoria) {
        case Kategoria::Jedzenie: return "jedzenie";
        case Kategoria::Rachunki: return "rachunki";
        case Kategoria::Rozrywka: return "rozrywka";
        case Kategoria::Zdrowie: return "zdrowie";
        case Kategoria::Wynagrodzenie: return "wynagrodzenie";
        case Kategoria::Inne: return "inne";
    }
    return "?";
}

std::string nazwa(Czestotliwosc czestotliwosc) {
    switch (czestotliwosc) {
        case Czestotliwosc::Tygodniowo: return "co tydzien";
        case Czestotliwosc::Miesiecznie: return "co miesiac";
        case Czestotliwosc::Rocznie: return "co rok";
    }
    return "?";
}

const std::vector<TypTransakcji>& wszystkieTypy() {
    static const std::vector<TypTransakcji> lista = {TypTransakcji::Przychod, TypTransakcji::Wydatek};
    return lista;
}

const std::vector<Kategoria>& wszystkieKategorie() {
    static const std::vector<Kategoria> lista = {Kategoria::Jedzenie, Kategoria::Rachunki,
                                                 Kategoria::Rozrywka, Kategoria::Zdrowie,
                                                 Kategoria::Wynagrodzenie, Kategoria::Inne};
    return lista;
}

const std::vector<Czestotliwosc>& wszystkieCzestotliwosci() {
    static const std::vector<Czestotliwosc> lista = {
        Czestotliwosc::Tygodniowo, Czestotliwosc::Miesiecznie, Czestotliwosc::Rocznie};
    return lista;
}

namespace {
// Szablon funkcji: ten sam kod działa dla każdego z trzech typów wyliczeniowych.
template <typename T>
T zNazwy(const std::vector<T>& wszystkie, const std::string& tekst, const std::string& co) {
    for (T wartosc : wszystkie) {
        if (nazwa(wartosc) == tekst) {
            return wartosc;
        }
    }
    throw BladDanych("Nieznana wartosc (" + co + "): " + tekst);
}
}  // namespace

TypTransakcji typZNazwy(const std::string& tekst) {
    return zNazwy(wszystkieTypy(), tekst, "typ transakcji");
}

Kategoria kategoriaZNazwy(const std::string& tekst) {
    return zNazwy(wszystkieKategorie(), tekst, "kategoria");
}

Czestotliwosc czestotliwoscZNazwy(const std::string& tekst) {
    return zNazwy(wszystkieCzestotliwosci(), tekst, "czestotliwosc");
}
