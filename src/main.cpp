// Budżet domowy - aplikacja tekstowa (w budowie).

#include "Data.h"

#include <iostream>

int main() {
    std::cout << "=== Budzet domowy ===\n";
    std::cout << "Dzisiaj jest " << Data::dzisiaj().tekst() << "\n";
    std::cout << "Program w budowie.\n";
    return 0;
}
