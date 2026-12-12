// Budżet domowy - aplikacja tekstowa.
// Uruchomienie: budzet.exe [plik_z_danymi]   (domyślnie budzet.dat)

#include "AplikacjaKonsolowa.h"
#include "Bledy.h"
#include "PlikBudzetu.h"

#include <iostream>
#include <string>

int main(int argc, char* argv[]) {
    std::string sciezka = argc > 1 ? argv[1] : "budzet.dat";
    try {
        Budzet budzet = PlikBudzetu::wczytaj(sciezka);
        AplikacjaKonsolowa aplikacja(budzet, std::cin, std::cout, sciezka, Data::dzisiaj());
        return aplikacja.uruchom();
    } catch (const BladDanych& e) {
        // Np. uszkodzony plik z danymi - kończymy, żeby go nie nadpisać.
        std::cerr << "Blad: " << e.what() << "\n";
        return 1;
    }
}
