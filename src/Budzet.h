#pragma once

#include "CelOszczednosciowy.h"
#include "Data.h"
#include "Profil.h"
#include "Transakcja.h"

#include <cstddef>
#include <optional>
#include <utility>
#include <vector>

// Wynik analizy budżetu - same liczby, bez formatowania.
// Interfejs (tekstowy, a później okienkowy) decyduje, jak je pokazać.
struct Podsumowanie {
    Grosze saldoPoczatkowe = 0;
    Grosze przychody = 0;
    Grosze wydatki = 0;
    Grosze odlozoneNaCele = 0;
    Grosze saldo = 0;
    // Tylko kategorie, w których były wydatki, w kolejności z wszystkieKategorie().
    std::vector<std::pair<Kategoria, Grosze>> wydatkiWgKategorii;
    Grosze wydatkiWMiesiacu = 0;  // w miesiącu podanej daty
    Grosze miesiecznyLimit = 0;   // 0 = brak limitu
    std::size_t liczbaTransakcji = 0;
    std::size_t liczbaCelow = 0;
    std::size_t celeOsiagniete = 0;
};

// Główna klasa modelu: przechowuje profil, transakcje i cele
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

    // ----- Transakcje cykliczne -----
    const std::vector<TransakcjaCykliczna>& cykliczne() const { return cykliczne_; }
    void dodajCykliczna(TransakcjaCykliczna transakcja);
    void usunCykliczna(std::size_t indeks);

    // Zamienia wszystkie płatności cykliczne, których termin minął
    // (do podanego dnia włącznie), na transakcje jednorazowe.
    // Zwraca liczbę zaksięgowanych płatności.
    int zaksiegujCykliczne(const Data& dzisiaj);

    // ----- Cele oszczędnościowe -----
    const std::vector<CelOszczednosciowy>& cele() const { return cele_; }
    void dodajCel(CelOszczednosciowy cel);
    // Wpłata zmniejsza saldo, więc nie można wpłacić więcej, niż się ma.
    void wplacNaCel(std::size_t indeks, Grosze kwota);
    // Usunięcie celu oddaje odłożone pieniądze z powrotem do salda.
    void usunCel(std::size_t indeks);

    // ----- Analiza -----
    Grosze sumaPrzychodow() const;
    Grosze sumaWydatkow() const;
    Grosze sumaOdlozonaNaCele() const;
    // saldo = saldo początkowe + przychody - wydatki - odłożone na cele
    Grosze saldo() const;
    Podsumowanie podsumowanie(const Data& dzisiaj) const;

private:
    static void sprawdzIndeks(std::size_t indeks, std::size_t rozmiar, const char* czego);

    std::optional<Profil> profil_;
    std::vector<TransakcjaJednorazowa> transakcje_;
    std::vector<TransakcjaCykliczna> cykliczne_;
    std::vector<CelOszczednosciowy> cele_;
};
