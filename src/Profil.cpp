#include "Profil.h"

#include "Walidacja.h"

Profil::Profil(std::string imie, Grosze saldoPoczatkowe, Grosze miesiecznyLimit)
    : imie_(sprawdzTekst(imie, "Imie")),
      saldoPoczatkowe_(sprawdzKwoteNieujemna(saldoPoczatkowe, "Saldo poczatkowe")),
      miesiecznyLimit_(sprawdzKwoteNieujemna(miesiecznyLimit, "Miesieczny limit")) {}

void Profil::ustawImie(const std::string& imie) {
    imie_ = sprawdzTekst(imie, "Imie");
}

void Profil::ustawSaldoPoczatkowe(Grosze saldo) {
    saldoPoczatkowe_ = sprawdzKwoteNieujemna(saldo, "Saldo poczatkowe");
}

void Profil::ustawMiesiecznyLimit(Grosze limit) {
    miesiecznyLimit_ = sprawdzKwoteNieujemna(limit, "Miesieczny limit");
}
