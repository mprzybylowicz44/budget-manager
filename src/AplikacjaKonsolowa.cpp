#include "AplikacjaKonsolowa.h"

#include "Bledy.h"
#include "PlikBudzetu.h"
#include "Walidacja.h"

#include <algorithm>
#include <iomanip>
#include <iostream>
#include <sstream>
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

std::string procent(double wartosc) {
    std::ostringstream wy;
    wy << std::fixed << std::setprecision(1) << wartosc << "%";
    return wy.str();
}

double udzial(Grosze czesc, Grosze calosc) {
    return calosc == 0 ? 0.0 : 100.0 * static_cast<double>(czesc) / static_cast<double>(calosc);
}

// Pasek postępu, np. [######----]
std::string pasek(double procentWartosc) {
    const int szerokosc = 20;
    int pelne = static_cast<int>(procentWartosc / 100.0 * szerokosc);
    pelne = std::max(0, std::min(szerokosc, pelne));
    return "[" + std::string(static_cast<std::size_t>(pelne), '#') +
           std::string(static_cast<std::size_t>(szerokosc - pelne), '-') + "]";
}

}  // namespace

AplikacjaKonsolowa::AplikacjaKonsolowa(Budzet& budzet, std::istream& wejscie,
                                       std::ostream& wyjscie, std::string sciezkaPliku,
                                       Data dzisiaj)
    : budzet_(budzet),
      we_(wejscie),
      wy_(wyjscie),
      sciezka_(std::move(sciezkaPliku)),
      dzisiaj_(dzisiaj) {}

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

        int zaksiegowane = budzet_.zaksiegujCykliczne(dzisiaj_);
        if (zaksiegowane > 0) {
            wy_ << "Zaksiegowano platnosci cykliczne: " << zaksiegowane << "\n";
            zapisz();
        }

        while (true) {
            wy_ << "\n========== MENU ==========\n"
                << "1. Dodaj przychod\n"
                << "2. Dodaj wydatek\n"
                << "3. Lista transakcji\n"
                << "4. Usun transakcje\n"
                << "5. Transakcje cykliczne\n"
                << "6. Cele oszczednosciowe\n"
                << "7. Podsumowanie finansowe\n"
                << "8. Profil\n"
                << "0. Wyjscie\n";
            int wybor = zapytajLiczbe("Wybor", 0, 8);
            try {
                switch (wybor) {
                    case 1: dodajTransakcje(TypTransakcji::Przychod); break;
                    case 2: dodajTransakcje(TypTransakcji::Wydatek); break;
                    case 3: pokazTransakcje(); break;
                    case 4: usunTransakcje(); break;
                    case 5: menuCyklicznych(); break;
                    case 6: menuCelow(); break;
                    case 7: pokazPodsumowanie(); break;
                    case 8: menuProfilu(); break;
                    default:
                        zapisz();
                        wy_ << "Dane zapisane. Do zobaczenia!\n";
                        return 0;
                }
            } catch (const BladDanych& e) {
                blad(e.what());
            }
        }
    } catch (const KoniecWejscia&) {
        if (budzet_.maProfil()) {
            zapisz();
        }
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

Czestotliwosc AplikacjaKonsolowa::zapytajCzestotliwosc() {
    const auto& lista = wszystkieCzestotliwosci();
    wy_ << "Czestotliwosc:\n";
    for (std::size_t i = 0; i < lista.size(); ++i) {
        wy_ << "  " << i + 1 << ". " << nazwa(lista[i]) << "\n";
    }
    int wybor = zapytajLiczbe("Czestotliwosc (numer)", 1, static_cast<int>(lista.size()));
    return lista[static_cast<std::size_t>(wybor - 1)];
}

void AplikacjaKonsolowa::blad(const std::string& komunikat) {
    wy_ << "  ! " << komunikat << "\n";
}

void AplikacjaKonsolowa::zapisz() {
    if (sciezka_.empty()) {
        return;
    }
    try {
        PlikBudzetu::zapisz(budzet_, sciezka_);
    } catch (const BladDanych& e) {
        blad(std::string("Nie udalo sie zapisac danych: ") + e.what());
    }
}

// ======================= Profil =======================

void AplikacjaKonsolowa::utworzProfil() {
    std::string imie = zapytajTekst("Imie");
    Grosze saldo = zapytajKwote("Saldo poczatkowe (zl)", true);
    Grosze limit = zapytajKwote("Miesieczny limit wydatkow (zl, 0 = brak)", true);
    budzet_.utworzProfil(Profil(imie, saldo, limit));
    zapisz();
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
        zapisz();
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
    zapisz();
    wy_ << "Dodano " << nazwa(typ) << ": " << zl(kwota) << ".\n";
    if (typ == TypTransakcji::Wydatek) {
        ostrzezeniaPoWydatku();
    }
}

void AplikacjaKonsolowa::ostrzezeniaPoWydatku() {
    Podsumowanie p = budzet_.podsumowanie(dzisiaj_);
    if (p.miesiecznyLimit > 0 && p.wydatkiWMiesiacu > p.miesiecznyLimit) {
        blad("Uwaga: przekroczono miesieczny limit wydatkow (" + zl(p.wydatkiWMiesiacu) + " z " +
             zl(p.miesiecznyLimit) + ").");
    }
    if (p.saldo < 0) {
        blad("Uwaga: saldo jest ujemne (" + zl(p.saldo) + ").");
    }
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
    zapisz();
    wy_ << "Usunieto transakcje.\n";
}

// ======================= Transakcje cykliczne =======================

void AplikacjaKonsolowa::menuCyklicznych() {
    while (true) {
        wy_ << "\n------ TRANSAKCJE CYKLICZNE ------\n"
            << "1. Lista\n"
            << "2. Dodaj\n"
            << "3. Usun\n"
            << "0. Powrot\n";
        int wybor = zapytajLiczbe("Wybor", 0, 3);
        try {
            switch (wybor) {
                case 1: pokazCykliczne(); break;
                case 2: dodajCykliczna(); break;
                case 3: usunCykliczna(); break;
                default: return;
            }
        } catch (const BladDanych& e) {
            blad(e.what());
        }
    }
}

void AplikacjaKonsolowa::pokazCykliczne() {
    const auto& lista = budzet_.cykliczne();
    if (lista.empty()) {
        wy_ << "Brak transakcji cyklicznych.\n";
        return;
    }
    wy_ << "\n" << lewo("Nr", 5) << lewo("Typ", 10) << prawo("Kwota", 12) << "  "
        << lewo("Kategoria", 15) << lewo("Opis", 20) << "Termin\n";
    for (std::size_t i = 0; i < lista.size(); ++i) {
        const TransakcjaCykliczna& c = lista[i];
        wy_ << lewo(std::to_string(i + 1) + ".", 5) << lewo(nazwa(c.typ()), 10)
            << prawo(zeZnakiem(c.wplywNaSaldo()), 12) << "  " << lewo(nazwa(c.kategoria()), 15)
            << lewo(c.opis(), 20) << c.opisTerminu() << "\n";
    }
}

void AplikacjaKonsolowa::dodajCykliczna() {
    wy_ << "\n--- Nowa transakcja cykliczna ---\n";
    int typ = zapytajLiczbe("Typ (1 = przychod, 2 = wydatek)", 1, 2);
    Grosze kwota = zapytajKwote("Kwota (zl)", false);
    Czestotliwosc czestotliwosc = zapytajCzestotliwosc();
    Data pierwsza = zapytajDate("Data pierwszej platnosci");
    Kategoria kategoria = zapytajKategorie();
    std::string opis = zapytajTekst("Opis");

    budzet_.dodajCykliczna(TransakcjaCykliczna(
        typ == 1 ? TypTransakcji::Przychod : TypTransakcji::Wydatek, kwota, opis, kategoria,
        czestotliwosc, pierwsza));
    int zaksiegowane = budzet_.zaksiegujCykliczne(dzisiaj_);
    zapisz();
    wy_ << "Dodano transakcje cykliczna.\n";
    if (zaksiegowane > 0) {
        wy_ << "Zaksiegowano platnosci, ktorych termin juz minal: " << zaksiegowane << "\n";
    }
    wy_ << "Nastepna platnosc: " << budzet_.cykliczne().back().nastepnaPlatnosc().tekst() << "\n";
}

void AplikacjaKonsolowa::usunCykliczna() {
    pokazCykliczne();
    if (budzet_.cykliczne().empty()) {
        return;
    }
    int numer = zapytajLiczbe("Numer do usuniecia (0 = anuluj)", 0,
                              static_cast<int>(budzet_.cykliczne().size()));
    if (numer == 0) {
        return;
    }
    budzet_.usunCykliczna(static_cast<std::size_t>(numer - 1));
    zapisz();
    wy_ << "Usunieto. Zaksiegowane juz platnosci zostaja na liscie transakcji.\n";
}

// ======================= Cele oszczędnościowe =======================

void AplikacjaKonsolowa::menuCelow() {
    while (true) {
        wy_ << "\n------ CELE OSZCZEDNOSCIOWE ------\n"
            << "1. Lista celow\n"
            << "2. Nowy cel\n"
            << "3. Wplata na cel\n"
            << "4. Usun cel\n"
            << "0. Powrot\n";
        int wybor = zapytajLiczbe("Wybor", 0, 4);
        try {
            switch (wybor) {
                case 1: pokazCele(); break;
                case 2: dodajCel(); break;
                case 3: wplacNaCel(); break;
                case 4: usunCel(); break;
                default: return;
            }
        } catch (const BladDanych& e) {
            blad(e.what());
        }
    }
}

void AplikacjaKonsolowa::pokazCele() {
    const auto& lista = budzet_.cele();
    if (lista.empty()) {
        wy_ << "Brak celow oszczednosciowych.\n";
        return;
    }
    wy_ << "\n";
    for (std::size_t i = 0; i < lista.size(); ++i) {
        const CelOszczednosciowy& cel = lista[i];
        wy_ << lewo(std::to_string(i + 1) + ".", 5) << lewo(cel.nazwa(), 20) << pasek(cel.postepProcent())
            << " " << prawo(procent(cel.postepProcent()), 6) << "  " << zl(cel.zgromadzono()) << " / "
            << zl(cel.kwotaDocelowa());
        if (cel.czyOsiagniety()) {
            wy_ << "  OSIAGNIETY";
        } else {
            wy_ << "  (brakuje " << zl(cel.pozostalo()) << ")";
        }
        wy_ << "\n";
    }
}

void AplikacjaKonsolowa::dodajCel() {
    wy_ << "\n--- Nowy cel oszczednosciowy ---\n";
    std::string nazwaCelu = zapytajTekst("Nazwa celu");
    Grosze kwota = zapytajKwote("Kwota docelowa (zl)", false);
    budzet_.dodajCel(CelOszczednosciowy(nazwaCelu, kwota));
    zapisz();
    wy_ << "Dodano cel \"" << nazwaCelu << "\".\n";
}

void AplikacjaKonsolowa::wplacNaCel() {
    pokazCele();
    if (budzet_.cele().empty()) {
        return;
    }
    int numer = zapytajLiczbe("Numer celu (0 = anuluj)", 0, static_cast<int>(budzet_.cele().size()));
    if (numer == 0) {
        return;
    }
    std::size_t indeks = static_cast<std::size_t>(numer - 1);
    wy_ << "Dostepne saldo: " << zl(budzet_.saldo()) << "\n";
    Grosze kwota = zapytajKwote("Kwota wplaty (zl)", false);
    budzet_.wplacNaCel(indeks, kwota);
    zapisz();
    const CelOszczednosciowy& cel = budzet_.cele()[indeks];
    wy_ << "Wplacono " << zl(kwota) << ". Postep: " << procent(cel.postepProcent()) << "\n";
    if (cel.czyOsiagniety()) {
        wy_ << "Gratulacje! Cel \"" << cel.nazwa() << "\" zostal osiagniety.\n";
    }
}

void AplikacjaKonsolowa::usunCel() {
    pokazCele();
    if (budzet_.cele().empty()) {
        return;
    }
    int numer = zapytajLiczbe("Numer celu do usuniecia (0 = anuluj)", 0,
                              static_cast<int>(budzet_.cele().size()));
    if (numer == 0) {
        return;
    }
    std::size_t indeks = static_cast<std::size_t>(numer - 1);
    Grosze zwrot = budzet_.cele()[indeks].zgromadzono();
    budzet_.usunCel(indeks);
    zapisz();
    wy_ << "Usunieto cel. Odlozone srodki (" << zl(zwrot) << ") wracaja do salda.\n";
}

// ======================= Podsumowanie =======================

void AplikacjaKonsolowa::pokazPodsumowanie() {
    Podsumowanie p = budzet_.podsumowanie(dzisiaj_);
    const std::size_t s = 24;
    const std::size_t k = 14;
    wy_ << "\n===== PODSUMOWANIE FINANSOWE (" << dzisiaj_.tekst() << ") =====\n"
        << lewo("Saldo poczatkowe:", s) << prawo(formatujKwote(p.saldoPoczatkowe), k) << " zl\n"
        << lewo("Suma przychodow:", s) << prawo("+" + formatujKwote(p.przychody), k) << " zl\n"
        << lewo("Suma wydatkow:", s) << prawo("-" + formatujKwote(p.wydatki), k) << " zl\n"
        << lewo("Odlozone na cele:", s) << prawo("-" + formatujKwote(p.odlozoneNaCele), k) << " zl\n"
        << std::string(s + k + 3, '-') << "\n"
        << lewo("AKTUALNE SALDO:", s) << prawo(formatujKwote(p.saldo), k) << " zl\n";

    if (!p.wydatkiWgKategorii.empty()) {
        wy_ << "\nWydatki wg kategorii:\n";
        for (const auto& [kategoria, kwota] : p.wydatkiWgKategorii) {
            wy_ << "  " << lewo(nazwa(kategoria), 16) << prawo(zl(kwota), 14) << "  "
                << prawo(procent(udzial(kwota, p.wydatki)), 6) << "\n";
        }
    }

    wy_ << "\nWydatki w tym miesiacu: " << zl(p.wydatkiWMiesiacu);
    if (p.miesiecznyLimit > 0) {
        wy_ << " z limitu " << zl(p.miesiecznyLimit) << " ("
            << procent(udzial(p.wydatkiWMiesiacu, p.miesiecznyLimit)) << ")";
        if (p.wydatkiWMiesiacu > p.miesiecznyLimit) {
            wy_ << "  LIMIT PRZEKROCZONY";
        }
    }
    wy_ << "\nLiczba transakcji: " << p.liczbaTransakcji << "\n"
        << "Cele oszczednosciowe: " << p.liczbaCelow << " (osiagniete: " << p.celeOsiagniete
        << ")\n";

    // Najbliższe płatności cykliczne, posortowane po terminie.
    std::vector<const TransakcjaCykliczna*> nadchodzace;
    for (const TransakcjaCykliczna& c : budzet_.cykliczne()) {
        nadchodzace.push_back(&c);
    }
    std::sort(nadchodzace.begin(), nadchodzace.end(),
              [](const TransakcjaCykliczna* a, const TransakcjaCykliczna* b) {
                  return a->nastepnaPlatnosc() < b->nastepnaPlatnosc();
              });
    if (!nadchodzace.empty()) {
        wy_ << "\nNajblizsze platnosci cykliczne:\n";
        for (std::size_t i = 0; i < nadchodzace.size() && i < 5; ++i) {
            const TransakcjaCykliczna* c = nadchodzace[i];
            wy_ << "  " << lewo(c->nastepnaPlatnosc().tekst(), 12)
                << prawo(zeZnakiem(c->wplywNaSaldo()), 12) << "  " << c->opis() << "\n";
        }
    }
}
