# Projekt 41 – Nietypowy pokaz slajdów (wxWidgets)

## Struktura
- `src/` – `main.cpp`, `Konfiguracja.h/.cpp`, `Okno.h/.cpp`
- `demo/zdjecia/` – 8 zdjęć + kopia `pokaz.cfg`
- `demo/zasoby/` – `tlo_stol.jpg`, `ramka_ozdobna.png`
- `demo/konfiguracje/` – `ozdobna.cfg`, `stol.cfg`, `bez_ramki.cfg`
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
├── Pokaz            program (Linux; na Windowsie skompiluj w Visual Studio)
├── pokaz.cfg        główna konfiguracja – opis każdej opcji w komentarzach
├── konfiguracje/    ozdobna.cfg, stol.cfg, bez_ramki.cfg
├── zdjecia/         zdjęcia do pokazu
└── zasoby/          tło i ramka ozdobna
```
W katalogu `build`: `./Pokaz` albo `./Pokaz konfiguracje/ozdobna.cfg`. Wyjście: Esc.
Ścieżki w plikach `.cfg` liczone są od katalogu uruchomienia.

## Klucze `pokaz.cfg`
Komentarze: linie od `#`. Wczytywane tylko przy starcie. Błędne lub nieznane opcje
są wypisywane w okienku przy starcie programu.

| klucz | przykład | znaczenie |
|---|---|---|
| slot | 0.22 0.30 0.32 0.45 -6 | środek x, y, szer., wys. (ułamki ekranu), kąt w stopniach |
| tlo | zasoby/tlo_stol.jpg | obraz tła (bez tej linii – jednolite ciemne tło) |
| ramka | tak / nie | czy zdjęcia mają ramkę |
| typ_ramki | polaroid / ozdobna | polaroid (szeroki dół) albo obraz `zasoby/ramka_ozdobna.png` |
| kolor_ramki | red / green / blue / black / white | kolor ramki (ozdobna: barwienie, white = oryginał) |
| zdjecie | 03_jezioro.jpg | kolejność pokazu – jedna linia na zdjęcie; brak linii = wszystkie alfabetycznie |

Stałe w kodzie (`Konfiguracja.h`): zmiana zdjęcia co 2.5 s, przejście 1 s, folder `zdjecia`,
szerokość ramki 15 px (polaroid, dół ×4) / 40 px (ozdobna), pokaz na monitorze głównym.

## Do zrobienia
- [ ] `doc/dokumentacja.tex`: imiona zamiast „Imię Nazwisko” (linie 17, 28, 30, 137, 140), godziny w tabeli.
- [ ] Sprawdzić zdanie o Visual Studio (linia ~127).
- [ ] Zbudować i sprawdzić w Visual Studio.
- [ ] `doc/dokumentacja.tex`: zaktualizować opis konfiguracji (tryby, podpisy i klucze RGB zostały usunięte).
- Znane ograniczenie: ramka ozdobna jest rozciągana (opisane w dokumentacji).
