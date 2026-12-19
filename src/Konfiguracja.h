#pragma once
#include <vector>
#include <wx/string.h>
#include <wx/arrstr.h>
#include <wx/colour.h>

// miejsce na zdjecie: srodek (x, y) i rozmiar (w, h) jako ulamki ekranu, kat w stopniach
struct Slot
{
	double x, y, w, h, kat;
};

// zdjecie do pokazania: plik, numer w kolejnosci (0 = bez numeru) i podpis
struct Zdjecie
{
	wxString plik;
	long kolejnosc = 0;
	wxString podpis;
};

struct Konfiguracja
{
	// --- opcje z pliku .cfg ---
	std::vector<Slot> sloty;          // slot = x y szer wys kat
	wxString tlo;                     // tlo = plik (puste = jednolity kolor)
	bool ramka = true;                // ramka = tak / nie
	wxString typRamki = "polaroid";   // typ_ramki = polaroid / ozdobna
	wxColour kolorRamki = wxColour(255, 255, 255);  // kolor_ramki = red / green / blue / black / white
	std::vector<Zdjecie> kolejnosc;   // zdjecie = plik ; numer ; podpis

	// --- stale, nie da sie ich zmienic w pliku .cfg ---
	static constexpr double SLOT_SZER = 0.30;    // domyslna szerokosc slotu (ulamek ekranu)
	static constexpr double SLOT_WYS = 0.40;     // domyslna wysokosc slotu (ulamek ekranu)
	static constexpr double SLOT_KAT = 0.0;      // domyslny kat slotu (stopnie)
	static constexpr double INTERWAL = 2.5;      // co ile sekund zmienia sie zdjecie
	static constexpr double PRZEJSCIE = 1.0;     // dlugosc plynnego przejscia (s)
	static constexpr int SZER_POLAROID = 15;     // szerokosc ramki polaroid (dol x4)
	static constexpr int SZER_OZDOBNA = 40;      // szerokosc ramki ozdobnej
	static const wxString KATALOG;               // folder ze zdjeciami
	static const wxString PLIK_RAMKI;            // obraz ramki ozdobnej
	static const wxColour KOLOR_TLA;             // kolor tla, gdy nie ma pliku tla

	wxArrayString bledy;              // problemy znalezione przy wczytywaniu

	bool Wczytaj(const wxString& nazwa);
};
