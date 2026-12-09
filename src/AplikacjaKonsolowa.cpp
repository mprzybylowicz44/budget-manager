#include "AplikacjaKonsolowa.h"

#include "Bledy.h"
#include "Walidacja.h"

#include <iostream>
#include <utility>

namespace {

std::string zl(Grosze kwota) {
    return formatujKwote(kwota) + " zl";
}

// Kwota ze znakiem: "+5000.00" dla przychodu, "-120.50" dla wydatku.
std::string zeZnakiem(Grosze kwota) {
    return (kwota > 0 ? "+" : "") + formatujKwote(kwota);
}

// Tekst dopełniony spacjami do podanej szerokości (wyrównany do lewej).
std::string lewo(const std::string& tekst, std::size_t szerokosc) {
    if (tekst.size() >= szerokosc) {
        return tekst + " ";
    }
    return tekst + std::string(szerokosc - tekst.size(), ' ');
}

// Tekst wyrównany do prawej.
std::string prawo(const std::string& tekst, std::size_t szerokosc) {
    if (tekst.size() >= szerokosc) {
        return tekst;
    }
    return std::string(szerokosc - tekst.size(), ' ') + tekst;
}

}  // namespace

AplikacjaKonsolowa::AplikacjaKonsolowa(Budzet& budzet, std::istream& wejscie,
                                       std::ostream& wyjscie, Data dzisiaj)
    : budzet_(budzet), we_(wejscie), wy_(wyjscie), dzisiaj_(dzisiaj) {}

// ======================= Pętla główna =======================

int AplikacjaKonsolowa::uruchom() {
    wy_ << "=== Budzet domowy ===\n";
    try {
        if (!budzet_.maProfil()) {
            wy_ << "Nie masz jeszcze profilu - utworzmy go.\n";
            utworzProfil();
        } else {
            wy_ << "Witaj, " << budzet_.profil().imie() << "!\n";
        }

        while (true) {
            wy_ << "\n========== MENU ==========\n"
                << "1. Dodaj przychod\n"
                << "2. Dodaj wydatek\n"
                << "3. Lista transakcji\n"
                << "4. Usun transakcje\n"
                << "5. Profil\n"
                << "0. Wyjscie\n";
            int wybor = zapytajLiczbe("Wybor", 0, 5);
            try {
                switch (wybor) {
                    case 1: dodajTransakcje(TypTransakcji::Przychod); break;
                    case 2: dodajTransakcje(TypTransakcji::Wydatek); break;
                    case 3: pokazTransakcje(); break;
                    case 4: usunTransakcje(); break;
                    case 5: menuProfilu(); break;
                    default:
                        wy_ << "Do zobaczenia!\n";
                        return 0;
                }
            } catch (const BladDanych& e) {
                blad(e.what());
            }
        }
    } catch (const KoniecWejscia&) {
        wy_ << "Koniec danych wejsciowych - zamykam program.\n";
        return 0;
    }
}

// ======================= Wczytywanie danych =======================

std::string AplikacjaKonsolowa::zapytaj(const std::string& pytanie) {
    wy_ << pytanie << ": ";
    std::string linia;
    if (!std::getline(we_, linia)) {
        wy_ << "\n";
        throw KoniecWejscia{};
    }
    return przytnij(linia);
}

std::string AplikacjaKonsolowa::zapytajTekst(const std::string& pytanie) {
    while (true) {
        try {
            return sprawdzTekst(zapytaj(pytanie), pytanie);
        } catch (const BladDanych& e) {
            blad(e.what());
        }
    }
}

Grosze AplikacjaKonsolowa::zapytajKwote(const std::string& pytanie, bool dopuscZero) {
    while (true) {
        try {
            Grosze kwota = parsujKwote(zapytaj(pytanie));
            if (kwota == 0 && !dopuscZero) {
                throw BladDanych("Kwota musi byc wieksza od zera.");
            }
            return kwota;
        } catch (const BladDanych& e) {
            blad(e.what());
        }
    }
}

Data AplikacjaKonsolowa::zapytajDate(const std::string& pytanie) {
    while (true) {
        std::string tekst = zapytaj(pytanie + " (RRRR-MM-DD, Enter = dzisiaj)");
        if (tekst.empty()) {
            return dzisiaj_;
        }
        try {
            return Data::zTekstu(tekst);
        } catch (const BladDanych& e) {
            blad(e.what());
        }
    }
}

int AplikacjaKonsolowa::zapytajLiczbe(const std::string& pytanie, int od, int doWlacznie) {
    while (true) {
        std::string tekst = zapytaj(pytanie);
        try {
            std::size_t przeczytane = 0;
            int liczba = std::stoi(tekst, &przeczytane);
            if (przeczytane == tekst.size() && liczba >= od && liczba <= doWlacznie) {
                return liczba;
            }
        } catch (const std::logic_error&) {
            // nie liczba - komunikat poniżej
        }
        blad("Wybierz liczbe od " + std::to_string(od) + " do " + std::to_string(doWlacznie) + ".");
    }
}

Kategoria AplikacjaKonsolowa::zapytajKategorie() {
    const auto& kategorie = wszystkieKategorie();
    wy_ << "Kategorie:\n";
    for (std::size_t i = 0; i < kategorie.size(); ++i) {
        wy_ << "  " << i + 1 << ". " << nazwa(kategorie[i]) << "\n";
    }
    int wybor = zapytajLiczbe("Kategoria (numer)", 1, static_cast<int>(kategorie.size()));
    return kategorie[static_cast<std::size_t>(wybor - 1)];
}

void AplikacjaKonsolowa::blad(const std::string& komunikat) {
    wy_ << "  ! " << komunikat << "\n";
}

// ======================= Profil =======================

void AplikacjaKonsolowa::utworzProfil() {
    std::string imie = zapytajTekst("Imie");
    Grosze saldo = zapytajKwote("Saldo poczatkowe (zl)", true);
    Grosze limit = zapytajKwote("Miesieczny limit wydatkow (zl, 0 = brak)", true);
    budzet_.utworzProfil(Profil(imie, saldo, limit));
    wy_ << "Profil utworzony. Witaj, " << imie << "!\n";
}

void AplikacjaKonsolowa::menuProfilu() {
    while (true) {
        const Profil& p = budzet_.profil();
        wy_ << "\n---------- PROFIL ----------\n"
            << "Imie:                " << p.imie() << "\n"
            << "Saldo poczatkowe:    " << zl(p.saldoPoczatkowe()) << "\n"
            << "Miesieczny limit:    "
            << (p.miesiecznyLimit() == 0 ? std::string("brak") : zl(p.miesiecznyLimit())) << "\n"
            << "1. Zmien imie\n"
            << "2. Zmien saldo poczatkowe\n"
            << "3. Zmien miesieczny limit\n"
            << "0. Powrot\n";
        int wybor = zapytajLiczbe("Wybor", 0, 3);
        if (wybor == 0) {
            return;
        }
        Profil& edytowany = budzet_.profil();
        if (wybor == 1) {
            edytowany.ustawImie(zapytajTekst("Nowe imie"));
        } else if (wybor == 2) {
            edytowany.ustawSaldoPoczatkowe(zapytajKwote("Nowe saldo poczatkowe (zl)", true));
        } else {
            edytowany.ustawMiesiecznyLimit(zapytajKwote("Nowy limit (zl, 0 = brak)", true));
        }
        wy_ << "Zapisano zmiany.\n";
    }
}

// ======================= Transakcje jednorazowe =======================

void AplikacjaKonsolowa::dodajTransakcje(TypTransakcji typ) {
    wy_ << "\n--- Nowy " << nazwa(typ) << " ---\n";
    Grosze kwota = zapytajKwote("Kwota (zl)", false);
    Data data = zapytajDate("Data");
    Kategoria kategoria = zapytajKategorie();
    std::string opis = zapytajTekst("Opis");
    budzet_.dodajTransakcje(TransakcjaJednorazowa(typ, kwota, opis, kategoria, data));
    wy_ << "Dodano " << nazwa(typ) << ": " << zl(kwota) << ".\n";
}

void AplikacjaKonsolowa::pokazTransakcje() {
    const auto& lista = budzet_.transakcje();
    if (lista.empty()) {
        wy_ << "Brak transakcji.\n";
        return;
    }
    wy_ << "\n" << lewo("Nr", 5) << lewo("Data", 12) << lewo("Typ", 10) << prawo("Kwota", 12)
        << "  " << lewo("Kategoria", 15) << "Opis\n";
    for (std::size_t i = 0; i < lista.size(); ++i) {
        const TransakcjaJednorazowa& t = lista[i];
        wy_ << lewo(std::to_string(i + 1) + ".", 5) << lewo(t.opisTerminu(), 12)
            << lewo(nazwa(t.typ()), 10) << prawo(zeZnakiem(t.wplywNaSaldo()), 12) << "  "
            << lewo(nazwa(t.kategoria()), 15) << t.opis() << "\n";
    }
    wy_ << "Saldo: " << zl(budzet_.saldo()) << "\n";
}

void AplikacjaKonsolowa::usunTransakcje() {
    pokazTransakcje();
    if (budzet_.transakcje().empty()) {
        return;
    }
    int numer = zapytajLiczbe("Numer transakcji do usuniecia (0 = anuluj)", 0,
                              static_cast<int>(budzet_.transakcje().size()));
    if (numer == 0) {
        return;
    }
    budzet_.usunTransakcje(static_cast<std::size_t>(numer - 1));
    wy_ << "Usunieto transakcje.\n";
}
