// Budżet domowy - aplikacja tekstowa.

#include "AplikacjaKonsolowa.h"

#include <iostream>

int main() {
    Budzet budzet;
    AplikacjaKonsolowa aplikacja(budzet, std::cin, std::cout, Data::dzisiaj());
    return aplikacja.uruchom();
}
