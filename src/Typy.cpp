#include "Typy.h"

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
