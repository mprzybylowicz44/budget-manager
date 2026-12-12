// Testy jednostkowe modelu obiektowego: każda grupa sprawdza jedną klasę
// (bez interfejsu i bez plików). Kod wyjścia: 0 = wszystko przeszło.

#include "../src/Bledy.h"
#include "../src/Budzet.h"

#include <iostream>
#include <string>

namespace {

int liczbaSprawdzen = 0;
int liczbaBledow = 0;

void zglosBlad(const char* plik, int linia, const std::string& opis) {
    ++liczbaBledow;
    std::cout << "  [BLAD] " << plik << ":" << linia << ": " << opis << "\n";
}

}  // namespace

// Sprawdza, czy warunek jest prawdziwy.
#define SPRAWDZ(warunek)                                  \
    do {                                                  \
        ++liczbaSprawdzen;                                \
        if (!(warunek)) {                                 \
            zglosBlad(__FILE__, __LINE__, #warunek);      \
        }                                                 \
    } while (0)

// Sprawdza, czy wyrażenie rzuca BladDanych (czyli czy złe dane są blokowane).
#define SPRAWDZ_BLAD(wyrazenie)                                                     \
    do {                                                                            \
        ++liczbaSprawdzen;                                                          \
        bool rzucil = false;                                                        \
        try {                                                                       \
            (void)(wyrazenie);                                                      \
        } catch (const BladDanych&) {                                               \
            rzucil = true;                                                          \
        }                                                                           \
        if (!rzucil) {                                                              \
            zglosBlad(__FILE__, __LINE__, std::string("brak BladDanych: ") + #wyrazenie); \
        }                                                                           \
    } while (0)

namespace {

// ---------------------------------------------------------------------------

void testKwot() {
    SPRAWDZ(parsujKwote("12") == 1200);
    SPRAWDZ(parsujKwote("12.5") == 1250);
    SPRAWDZ(parsujKwote("12,50") == 1250);
    SPRAWDZ(parsujKwote(" 0.07 ") == 7);
    SPRAWDZ(parsujKwote("0") == 0);
    SPRAWDZ_BLAD(parsujKwote("-5"));
    SPRAWDZ_BLAD(parsujKwote("abc"));
    SPRAWDZ_BLAD(parsujKwote("1.234"));
    SPRAWDZ_BLAD(parsujKwote(""));
    SPRAWDZ_BLAD(parsujKwote("1.2.3"));
    SPRAWDZ_BLAD(parsujKwote("."));
    SPRAWDZ_BLAD(parsujKwote("99999999999999"));
    SPRAWDZ(formatujKwote(1250) == "12.50");
    SPRAWDZ(formatujKwote(7) == "0.07");
    SPRAWDZ(formatujKwote(-12050) == "-120.50");
    // Dlaczego grosze: na double 0.10 + 0.20 != 0.30, na groszach liczy się dokładnie.
    SPRAWDZ(parsujKwote("0.10") + parsujKwote("0.20") == parsujKwote("0.30"));
}

void testDat() {
    SPRAWDZ(Data::czyPrzestepny(2024));
    SPRAWDZ(Data::czyPrzestepny(2000));
    SPRAWDZ(!Data::czyPrzestepny(2026));
    SPRAWDZ(!Data::czyPrzestepny(1900));
    SPRAWDZ_BLAD(Data(2026, 2, 29));
    SPRAWDZ_BLAD(Data(2026, 13, 1));
    SPRAWDZ_BLAD(Data(2026, 4, 31));
    SPRAWDZ_BLAD(Data(2026, 1, 0));
    SPRAWDZ(Data(2024, 2, 29).tekst() == "2024-02-29");
    SPRAWDZ(Data::zTekstu("2026-12-06") == Data(2026, 12, 6));
    SPRAWDZ(Data::zTekstu("06.12.2026") == Data(2026, 12, 6));
    SPRAWDZ_BLAD(Data::zTekstu("2026-12"));
    SPRAWDZ_BLAD(Data::zTekstu("jutro"));
    SPRAWDZ_BLAD(Data::zTekstu("2026-12-06x"));
    SPRAWDZ_BLAD(Data::zTekstu("2026/12/06"));
    SPRAWDZ(Data(2026, 12, 28).poDniach(7) == Data(2027, 1, 4));
    SPRAWDZ(Data(2026, 1, 31).poMiesiacach(1) == Data(2026, 2, 28));
    SPRAWDZ(Data(2026, 11, 15).poMiesiacach(2) == Data(2027, 1, 15));
    SPRAWDZ(Data(2026, 3, 1) > Data(2026, 2, 28));
    SPRAWDZ(Data(2025, 12, 31) < Data(2026, 1, 1));
}

void testTransakcji() {
    const Data d(2026, 1, 1);
    SPRAWDZ_BLAD(TransakcjaJednorazowa(TypTransakcji::Wydatek, -100, "x", Kategoria::Inne, d));
    SPRAWDZ_BLAD(TransakcjaJednorazowa(TypTransakcji::Wydatek, 0, "x", Kategoria::Inne, d));
    SPRAWDZ_BLAD(TransakcjaJednorazowa(TypTransakcji::Wydatek, 100, "   ", Kategoria::Inne, d));
    SPRAWDZ_BLAD(TransakcjaJednorazowa(TypTransakcji::Wydatek, 100, "a|b", Kategoria::Inne, d));

    TransakcjaJednorazowa wydatek(TypTransakcji::Wydatek, 1000, "  Kino  ", Kategoria::Rozrywka, d);
    SPRAWDZ(wydatek.opis() == "Kino");
    SPRAWDZ(wydatek.wplywNaSaldo() == -1000);
    TransakcjaJednorazowa przychod(TypTransakcji::Przychod, 1000, "Zwrot", Kategoria::Inne, d);
    SPRAWDZ(przychod.wplywNaSaldo() == 1000);

    // Polimorfizm: wywołanie przez referencję do klasy bazowej
    // uruchamia wersję metody z klasy pochodnej.
    const Transakcja& jakoBaza = wydatek;
    SPRAWDZ(jakoBaza.opisTerminu() == "2026-01-01");
}

void testCyklicznych() {
    // Co miesiąc od 31 stycznia: luty ma 28 dni, ale marzec wraca na 31.
    TransakcjaCykliczna czynsz(TypTransakcji::Wydatek, 150000, "Czynsz", Kategoria::Rachunki,
                               Czestotliwosc::Miesiecznie, Data(2026, 1, 31));
    TransakcjaJednorazowa pierwsza = czynsz.zaksieguj();
    SPRAWDZ(pierwsza.data() == Data(2026, 1, 31));
    SPRAWDZ(pierwsza.kwota() == 150000);
    SPRAWDZ(czynsz.nastepnaPlatnosc() == Data(2026, 2, 28));
    czynsz.zaksieguj();
    SPRAWDZ(czynsz.nastepnaPlatnosc() == Data(2026, 3, 31));
    SPRAWDZ(czynsz.opisTerminu() == "co miesiac, nastepna: 2026-03-31");

    TransakcjaCykliczna kieszonkowe(TypTransakcji::Przychod, 5000, "Kieszonkowe", Kategoria::Inne,
                                    Czestotliwosc::Tygodniowo, Data(2026, 12, 28));
    kieszonkowe.zaksieguj();
    SPRAWDZ(kieszonkowe.nastepnaPlatnosc() == Data(2027, 1, 4));

    // Co rok od 29 lutego: w latach nieprzestępnych 28 lutego, potem znów 29.
    TransakcjaCykliczna roczna(TypTransakcji::Wydatek, 10000, "Abonament", Kategoria::Rozrywka,
                               Czestotliwosc::Rocznie, Data(2024, 2, 29));
    roczna.zaksieguj();
    SPRAWDZ(roczna.nastepnaPlatnosc() == Data(2025, 2, 28));
    roczna.zaksieguj();
    roczna.zaksieguj();
    roczna.zaksieguj();
    SPRAWDZ(roczna.nastepnaPlatnosc() == Data(2028, 2, 29));

    SPRAWDZ(czynsz.czyWymagalna(Data(2026, 3, 31)));
    SPRAWDZ(!czynsz.czyWymagalna(Data(2026, 3, 30)));
}

void testCelow() {
    SPRAWDZ_BLAD(CelOszczednosciowy("Rower", 0));
    SPRAWDZ_BLAD(CelOszczednosciowy("Rower", -100));
    SPRAWDZ_BLAD(CelOszczednosciowy("", 100));
    SPRAWDZ_BLAD(CelOszczednosciowy("Rower", 100, 200));

    CelOszczednosciowy rower("Rower", 200000);
    SPRAWDZ(rower.postepProcent() == 0.0);
    rower.wplac(50000);
    SPRAWDZ(rower.zgromadzono() == 50000);
    SPRAWDZ(rower.pozostalo() == 150000);
    SPRAWDZ(rower.postepProcent() == 25.0);
    SPRAWDZ_BLAD(rower.wplac(0));
    SPRAWDZ_BLAD(rower.wplac(-10));
    SPRAWDZ_BLAD(rower.wplac(150001));
    rower.wplac(150000);
    SPRAWDZ(rower.czyOsiagniety());
    SPRAWDZ_BLAD(rower.wplac(1));
}

void testProfilu() {
    SPRAWDZ_BLAD(Profil("", 0, 0));
    SPRAWDZ_BLAD(Profil("Jan", -1, 0));
    SPRAWDZ_BLAD(Profil("Jan", 0, -1));
    Profil p("Jan", 100000, 0);
    p.ustawImie("Jan Kowalski");
    p.ustawMiesiecznyLimit(50000);
    SPRAWDZ(p.imie() == "Jan Kowalski");
    SPRAWDZ(p.miesiecznyLimit() == 50000);
    SPRAWDZ_BLAD(p.ustawSaldoPoczatkowe(-5));
    SPRAWDZ(p.saldoPoczatkowe() == 100000);  // po błędzie wartość bez zmian
}

void testBudzetu() {
    Budzet b;
    SPRAWDZ(!b.maProfil());
    SPRAWDZ_BLAD(b.profil());
    b.utworzProfil(Profil("Ala", 100000, 50000));

    b.dodajTransakcje(TransakcjaJednorazowa(TypTransakcji::Przychod, 500000, "Pensja",
                                            Kategoria::Wynagrodzenie, Data(2026, 12, 1)));
    b.dodajTransakcje(TransakcjaJednorazowa(TypTransakcji::Wydatek, 12050, "Zakupy",
                                            Kategoria::Jedzenie, Data(2026, 12, 5)));
    b.dodajTransakcje(TransakcjaJednorazowa(TypTransakcji::Wydatek, 30000, "Prad",
                                            Kategoria::Rachunki, Data(2026, 11, 20)));

    SPRAWDZ(b.transakcje().front().data() == Data(2026, 11, 20));  // posortowane po dacie
    SPRAWDZ(b.sumaPrzychodow() == 500000);
    SPRAWDZ(b.sumaWydatkow() == 42050);
    SPRAWDZ(b.saldo() == 557950);

    b.dodajCel(CelOszczednosciowy("Wakacje", 200000));
    b.wplacNaCel(0, 50000);
    SPRAWDZ(b.saldo() == 507950);
    SPRAWDZ_BLAD(b.wplacNaCel(0, 600000));  // więcej niż saldo
    SPRAWDZ_BLAD(b.wplacNaCel(5, 100));     // nie ma takiego celu
    SPRAWDZ_BLAD(b.usunTransakcje(10));

    Podsumowanie p = b.podsumowanie(Data(2026, 12, 6));
    SPRAWDZ(p.przychody == 500000);
    SPRAWDZ(p.wydatki == 42050);
    SPRAWDZ(p.odlozoneNaCele == 50000);
    SPRAWDZ(p.saldo == 507950);
    SPRAWDZ(p.wydatkiWMiesiacu == 12050);  // listopadowy prąd się nie liczy
    SPRAWDZ(p.miesiecznyLimit == 50000);
    SPRAWDZ(p.wydatkiWgKategorii.size() == 2);
    SPRAWDZ(p.wydatkiWgKategorii[0].first == Kategoria::Jedzenie);
    SPRAWDZ(p.wydatkiWgKategorii[1].second == 30000);
    SPRAWDZ(p.liczbaCelow == 1 && p.celeOsiagniete == 0);

    // Usunięcie celu oddaje pieniądze do salda.
    b.usunCel(0);
    SPRAWDZ(b.saldo() == 557950);

    // Pensja co miesiąc od 10.10, dziś 06.12 -> zaksięgowane 10.10 i 10.11.
    b.dodajCykliczna(TransakcjaCykliczna(TypTransakcji::Przychod, 400000, "Pensja 2",
                                         Kategoria::Wynagrodzenie, Czestotliwosc::Miesiecznie,
                                         Data(2026, 10, 10)));
    SPRAWDZ(b.zaksiegujCykliczne(Data(2026, 12, 6)) == 2);
    SPRAWDZ(b.cykliczne()[0].nastepnaPlatnosc() == Data(2026, 12, 10));
    SPRAWDZ(b.transakcje().size() == 5);
    SPRAWDZ(b.zaksiegujCykliczne(Data(2026, 12, 6)) == 0);  // drugi raz nic nowego
    SPRAWDZ(b.sumaPrzychodow() == 1300000);
}

}  // namespace

int main() {
    struct Grupa {
        const char* nazwa;
        void (*funkcja)();
    };
    const Grupa grupy[] = {
        {"kwoty", testKwot},
        {"daty", testDat},
        {"transakcje", testTransakcji},
        {"transakcje cykliczne", testCyklicznych},
        {"cele oszczednosciowe", testCelow},
        {"profil", testProfilu},
        {"budzet i podsumowanie", testBudzetu},
    };

    for (const Grupa& g : grupy) {
        int bledyPrzed = liczbaBledow;
        try {
            g.funkcja();
        } catch (const std::exception& e) {
            zglosBlad(__FILE__, __LINE__, std::string("nieoczekiwany wyjatek: ") + e.what());
        }
        std::cout << (liczbaBledow == bledyPrzed ? "[OK]   " : "[BLAD] ") << g.nazwa << "\n";
    }

    std::cout << "\nSprawdzen: " << liczbaSprawdzen << ", bledow: " << liczbaBledow << "\n";
    return liczbaBledow == 0 ? 0 : 1;
}
