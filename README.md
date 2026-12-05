# Projekt 41 – Nietypowy pokaz slajdów (wxWidgets)

## Struktura
- `src/` – `main.cpp`, `Konfiguracja.h/.cpp`, `Okno.h/.cpp`
- `demo/zdjecia/` – 8 zdjęć + `pokaz.cfg` (katalog uruchomienia)
- `demo/zasoby/` – `tlo_stol.jpg`, `ramka_ozdobna.png`
- `demo/konfiguracje/` – `losowy.cfg`, `lista.cfg`, `ramka.cfg`
- `doc/` – `dokumentacja.tex`, `dokumentacja.pdf`, `rysunki/`

## Kompilacja (Linux)
```
cmake -S . -B build/cmake -DCMAKE_RUNTIME_OUTPUT_DIRECTORY=$PWD/build
cmake --build build/cmake
```
Visual Studio: pliki z `src/` dodać do projektu wxWidgets, C++17.

## Uruchomienie – katalog `build/`
```
build/
├── Pokaz            program
├── pokaz.cfg        główna konfiguracja – opis każdej opcji w komentarzach
├── konfiguracje/    losowy.cfg, lista.cfg, ramka.cfg
├── zdjecia/         zdjęcia do pokazu
├── zasoby/          tło i ramka ozdobna
└── cmake/           pliki kompilacji (nie ruszać)
```
W katalogu `build`: `./Pokaz` albo `./Pokaz konfiguracje/ramka.cfg`. Wyjście: Esc.
Ścieżki w plikach `.cfg` liczone są od katalogu uruchomienia.

## Klucze `pokaz.cfg`
Komentarze: linie od `#`. Wczytywane tylko przy starcie.

| klucz | przykład | znaczenie |
|---|---|---|
| interwal | 2.5 | co ile sekund zmiana zdjęcia |
| przejscie | 1.0 | czas przejścia (s) |
| tryb | sloty / lista / losowy | tryb pokazu |
| tlo | tlo.jpg | plik tła |
| kolor_tla | 40 35 30 | kolor tła (R G B) |
| ramka | brak / zwykla / polaroid / plik | rodzaj ramki |
| kolor_ramki | 250 250 245 | kolor ramki (`plik`: barwienie, 255 255 255 = bez zmian) |
| szerokosc_ramki | 15 | grubość ramki w px (polaroid: dół ×4) |
| plik_ramki | ../zasoby/ramka_ozdobna.png | obraz ramki dla `ramka = plik` |
| katalog | zdjecia | folder ze zdjęciami (puste = katalog uruchomienia) |
| maks_zdjec | 7 | tryb losowy: maks. liczba zdjęć |
| monitor | 1 | numer monitora (0 = główny) |
| slot | 0.22 0.30 0.32 0.45 -6 | środek x, y, szer., wys. (ułamki ekranu), kąt |
| zdjecie | a.jpg ; 1 ; Podpis | tryb lista: plik ; slot ; podpis |

Ramka ozdobna w `pokaz.cfg`:
```
ramka = plik
plik_ramki = ../zasoby/ramka_ozdobna.png
szerokosc_ramki = 40
kolor_ramki = 255 255 255
```

## Do zrobienia
- [ ] `doc/dokumentacja.tex`: imiona zamiast „Imię Nazwisko” (linie 17, 28, 30, 137, 140), godziny w tabeli.
- [ ] Sprawdzić zdanie o Visual Studio (linia ~127).
- [ ] Zbudować i sprawdzić w Visual Studio.
- Znane ograniczenie: ramka z pliku jest rozciągana (opisane w dokumentacji).
