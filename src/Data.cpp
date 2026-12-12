#include "Data.h"

#include "Bledy.h"

#include <algorithm>
#include <ctime>
#include <iomanip>
#include <sstream>

Data::Data(int rok, int miesiac, int dzien) : rok_(rok), miesiac_(miesiac), dzien_(dzien) {
    if (rok < 1900 || rok > 2200 || miesiac < 1 || miesiac > 12 || dzien < 1 ||
        dzien > dniWMiesiacu(rok, miesiac)) {
        throw BladDanych("Niepoprawna data: " + std::to_string(rok) + "-" +
                         std::to_string(miesiac) + "-" + std::to_string(dzien));
    }
}

Data Data::zTekstu(const std::string& tekst) {
    std::istringstream we(tekst);
    int a = 0;
    int b = 0;
    int c = 0;
    char separator1 = 0;
    char separator2 = 0;
    std::string reszta;
    if (!(we >> a >> separator1 >> b >> separator2 >> c) || (we >> reszta, !reszta.empty())) {
        throw BladDanych("Niepoprawny format daty: \"" + tekst +
                         "\" (uzyj RRRR-MM-DD albo DD.MM.RRRR).");
    }
    if (separator1 == '-' && separator2 == '-') {
        return Data(a, b, c);  // RRRR-MM-DD
    }
    if (separator1 == '.' && separator2 == '.') {
        return Data(c, b, a);  // DD.MM.RRRR
    }
    throw BladDanych("Niepoprawny format daty: \"" + tekst + "\" (uzyj RRRR-MM-DD albo DD.MM.RRRR).");
}

Data Data::dzisiaj() {
    std::time_t teraz = std::time(nullptr);
    std::tm czas{};
#ifdef _WIN32
    localtime_s(&czas, &teraz);
#else
    localtime_r(&teraz, &czas);
#endif
    return Data(czas.tm_year + 1900, czas.tm_mon + 1, czas.tm_mday);
}

bool Data::czyPrzestepny(int rok) {
    return (rok % 4 == 0 && rok % 100 != 0) || rok % 400 == 0;
}

int Data::dniWMiesiacu(int rok, int miesiac) {
    static const int dni[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    if (miesiac == 2 && czyPrzestepny(rok)) {
        return 29;
    }
    return dni[miesiac - 1];
}

std::string Data::tekst() const {
    std::ostringstream wy;
    wy << std::setfill('0') << std::setw(4) << rok_ << "-" << std::setw(2) << miesiac_ << "-"
       << std::setw(2) << dzien_;
    return wy.str();
}

Data Data::poDniach(int dni) const {
    int r = rok_;
    int m = miesiac_;
    int d = dzien_;
    for (int i = 0; i < dni; ++i) {
        if (++d > dniWMiesiacu(r, m)) {
            d = 1;
            if (++m > 12) {
                m = 1;
                ++r;
            }
        }
    }
    return Data(r, m, d);
}

Data Data::poMiesiacach(int miesiace) const {
    int liczonyOdZera = (miesiac_ - 1) + miesiace;
    int r = rok_ + liczonyOdZera / 12;
    int m = liczonyOdZera % 12 + 1;
    int d = std::min(dzien_, dniWMiesiacu(r, m));
    return Data(r, m, d);
}
