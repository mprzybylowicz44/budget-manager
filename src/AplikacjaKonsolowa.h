#pragma once

#include "Budzet.h"

#include <iosfwd>
#include <string>

// Wyjątek: skończyły się dane wejściowe (np. Ctrl+Z albo koniec pliku).
// Dzięki niemu program kończy się porządnie zamiast pytać w nieskończoność.
struct KoniecWejscia {};

// Interfejs tekstowy. Czyta z dowolnego strumienia wejściowego i pisze
// do dowolnego wyjściowego - w programie to konsola (std::cin / std::cout),
// a w testach napisy w pamięci (std::istringstream / std::ostringstream).
class AplikacjaKonsolowa {
public:
    // sciezkaPliku: gdzie zapisywać dane; pusty tekst = bez zapisu (testy).
    // dzisiaj: data "dzisiejsza" - w testach podajemy stałą, żeby wyniki były powtarzalne.
    AplikacjaKonsolowa(Budzet& budzet, std::istream& wejscie, std::ostream& wyjscie,
                       std::string sciezkaPliku, Data dzisiaj);

    // Główna pętla programu. Zwraca kod wyjścia (0 = poprawne zakończenie).
    int uruchom();

private:
    // ----- Wczytywanie danych: każda funkcja pyta, aż dostanie poprawną wartość -----
    std::string zapytaj(const std::string& pytanie);
    std::string zapytajTekst(const std::string& pytanie);
    Grosze zapytajKwote(const std::string& pytanie, bool dopuscZero);
    Data zapytajDate(const std::string& pytanie);
    int zapytajLiczbe(const std::string& pytanie, int od, int doWlacznie);
    Kategoria zapytajKategorie();
    Czestotliwosc zapytajCzestotliwosc();

    void blad(const std::string& komunikat);
    void zapisz();

    // ----- Ekrany -----
    void utworzProfil();
    void menuProfilu();
    void dodajTransakcje(TypTransakcji typ);
    void pokazTransakcje();
    void usunTransakcje();
    void menuCyklicznych();
    void pokazCykliczne();
    void dodajCykliczna();
    void usunCykliczna();
    void menuCelow();
    void pokazCele();
    void dodajCel();
    void wplacNaCel();
    void usunCel();
    void pokazPodsumowanie();
    void ostrzezeniaPoWydatku();

    Budzet& budzet_;
    std::istream& we_;
    std::ostream& wy_;
    std::string sciezka_;
    Data dzisiaj_;
};
