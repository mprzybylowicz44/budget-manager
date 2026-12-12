#include "CelOszczednosciowy.h"

#include "Bledy.h"
#include "Walidacja.h"

CelOszczednosciowy::CelOszczednosciowy(std::string nazwa, Grosze kwotaDocelowa, Grosze zgromadzono)
    : nazwa_(sprawdzTekst(nazwa, "Nazwa celu")),
      kwotaDocelowa_(sprawdzKwoteDodatnia(kwotaDocelowa, "Kwota docelowa")),
      zgromadzono_(sprawdzKwoteNieujemna(zgromadzono, "Zgromadzona kwota")) {
    if (zgromadzono_ > kwotaDocelowa_) {
        throw BladDanych("Zgromadzona kwota nie moze przekraczac kwoty docelowej.");
    }
}

double CelOszczednosciowy::postepProcent() const {
    return 100.0 * static_cast<double>(zgromadzono_) / static_cast<double>(kwotaDocelowa_);
}

void CelOszczednosciowy::wplac(Grosze kwota) {
    sprawdzKwoteDodatnia(kwota, "Kwota wplaty");
    if (czyOsiagniety()) {
        throw BladDanych("Cel \"" + nazwa_ + "\" jest juz osiagniety.");
    }
    if (kwota > pozostalo()) {
        throw BladDanych("Wplata przekracza brakujaca kwote (" + formatujKwote(pozostalo()) +
                         " zl).");
    }
    zgromadzono_ += kwota;
}
