# Projekt: Aplikacja do planowania budżetu 
## Wymagania funkcjonalne
- Zarządzanie profilem użytkownika: tworzenie profilu wraz z wszystkimi danymi dotyczącymi budżetu oraz możliwość ich edycji
- Rejestracja transakcji jednorazowych: dodawanie i przeglądanie pojedynczych przychodów oraz wydatków wraz z kwotą, datą i opisem.
- Obsługa transakcji cyklicznych: definiowanie stałych przychodów (np. wynagrodzenie) oraz wydatków stałych (np. rachunki, subskrypcje) z wyznaczaniem daty kolejnej płatności.
- Kategoryzacja wydatków: przypisywanie wydatków do określonych kategorii (jedzenie, rachunki, rozrywka, zdrowie, wynagrodzenie, inne).
- Cele oszczędnościowe: tworzenie celów finansowych z kwotą docelową, dokonywanie wpłat oraz sprawdzanie postępu ich realizacji.
- Analiza i raportowanie budżetu: wyliczanie sumy przychodów, sumy wydatków, aktualnego salda, generowanie podsumowania finansowego.
- Walidacja danych i obsługa błędów: blokowanie wprowadzania ujemnych kwot transakcji oraz informowanie użytkownika o błędach.
- Interfejs graficzny: obsługa wszystkich funkcji programu za pomocą aplikacji okienkowej.

## Stan realizacji

Aplikacja jest obecnie w wersji tekstowej (konsola).

- [x] Klasy podstawowe: kwoty w groszach, daty, reguły walidacji
- [x] Rejestracja transakcji jednorazowych
- [x] Kategoryzacja wydatków
- [x] Walidacja danych i obsługa błędów
- [x] Zarządzanie profilem użytkownika
- [x] Analiza i raportowanie budżetu
- [x] Cele oszczędnościowe
- [x] Obsługa transakcji cyklicznych
- [x] Zapis danych w pliku (dane zostają po zamknięciu programu)
- [x] Testy jednostkowe modelu obiektowego
- [ ] Interfejs graficzny

## Kompilacja i uruchomienie

Wymagania: Windows oraz Visual Studio z narzędziami C++ (kompilator MSVC).

```powershell
.\build.ps1
.\build\budzet.exe
```

Kwoty można wpisywać z kropką lub przecinkiem (`12.50`, `12,50`), a daty jako
`RRRR-MM-DD` lub `DD.MM.RRRR`. Pusty Enter przy dacie oznacza dzisiaj.

Dane zapisują się w pliku `budzet.dat`. Można podać własny plik:
`.\build\budzet.exe moj_budzet.dat`.

## Testy jednostkowe

Testy sprawdzają każdą klasę modelu osobno (kwoty, daty, transakcje, cele,
profil, budżet), także błędne dane, które muszą zostać odrzucone.

```powershell
.\build.ps1
.\test.ps1
```
